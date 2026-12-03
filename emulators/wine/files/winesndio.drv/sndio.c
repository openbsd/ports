/*
 * sndio driver (unixlib)
 *
 * Copyright 2011 Andrew Eikum for CodeWeavers
 *           2022 Huw Davies
 * Copyright 2026 Thomas Frohwein
 * Copyright 2026 Jonathan Armani
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA
 */

#if 0
#pragma makedep unix
#endif

#include "config.h"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <poll.h>
#include <pthread.h>
#include <sndio.h>

#include "ntstatus.h"
#include "winternl.h"
#include "initguid.h"
#include "audioclient.h"
#include "mmddk.h"

#include "wine/debug.h"
#include "wine/unixlib.h"

#include "../mmdevapi/unixlib.h"

#define SNDIO_MAX_CHANNELS 8

struct sndio_stream
{
    WAVEFORMATEX *fmt;
    EDataFlow flow;
    UINT flags;
    AUDCLNT_SHAREMODE share;
    HANDLE event;
    HANDLE timer_thread;

    struct sio_hdl *hdl;
    struct sio_par par;
    struct pollfd *pfds;

    BOOL playing, mute, please_quit, dead, is_float;
    UINT64 written_frames, last_pos_frames;
    UINT64 sent_frames;        /* padding included */
    UINT64 data_end_frames;    /* sent_frames at the last data frame */
    UINT64 played_frames;
    UINT64 last_played_frames;
    UINT32 period_frames, bufsize_frames, tmp_buffer_frames;
    UINT32 held_frames;
    UINT32 lcl_offs_frames;    /* offs into local_buffer where valid data starts */
    UINT32 partial_bytes;
    UINT32 pad_owed_bytes;
    BYTE carry[SNDIO_MAX_CHANNELS * 4]; /* capture: start of an incomplete frame */
    UINT32 carry_bytes;
    UINT32 bpf;                         /* render: bytes per frame sent to sndio */
    BOOL dmix_on;                       /* render: mixed down to stereo */
    float dmix[2][SNDIO_MAX_CHANNELS];
    UINT32 stall_ticks, stall_limit;
    unsigned int volume;
    REFERENCE_TIME period;

    BYTE *local_buffer, *tmp_buffer;
    INT32 getbuf_last; /* <0 when using tmp_buffer */

    pthread_mutex_t lock;
};

WINE_DEFAULT_DEBUG_CHANNEL(sndio);

static const REFERENCE_TIME def_period = 200000; /* 100 Hz clock */
static const REFERENCE_TIME min_period = 50000;

static ULONG_PTR zero_bits = 0;

static pthread_mutex_t caps_lock = PTHREAD_MUTEX_INITIALIZER;
static struct
{
    BOOL valid;
    unsigned int rate, chan;
} caps[2] = { { FALSE, 48000, 2 }, { FALSE, 48000, 2 } }; /* eRender, eCapture */

static NTSTATUS sndio_not_implemented(void *args)
{
    return STATUS_SUCCESS;
}

/* copied from kernelbase */
static int muldiv( int a, int b, int c )
{
    LONGLONG ret;

    if (!c) return -1;

    /* We want to deal with a positive divisor to simplify the logic. */
    if (c < 0)
    {
        a = -a;
        c = -c;
    }

    /* If the result is positive, we "add" to round. else, we subtract to round. */
    if ((a < 0 && b < 0) || (a >= 0 && b >= 0))
        ret = (((LONGLONG)a * b) + (c / 2)) / c;
    else
        ret = (((LONGLONG)a * b) - (c / 2)) / c;

    if (ret > 2147483647 || ret < -2147483647) return -1;
    return ret;
}

static void sndio_lock(struct sndio_stream *stream)
{
    pthread_mutex_lock(&stream->lock);
}

static void sndio_unlock(struct sndio_stream *stream)
{
    pthread_mutex_unlock(&stream->lock);
}

static NTSTATUS sndio_unlock_result(struct sndio_stream *stream,
                                    HRESULT *result, HRESULT value)
{
    *result = value;
    sndio_unlock(stream);
    return STATUS_SUCCESS;
}

static struct sndio_stream *handle_get_stream(stream_handle h)
{
    return (struct sndio_stream *)(UINT_PTR)h;
}

static const char *sndio_device_name(const char *device)
{
    return (device && device[0]) ? device : SIO_DEVANY;
}

/* only a success is cached, so that a sndiod started later is picked up */
static BOOL sndio_probe(const char *device, EDataFlow flow, unsigned int *rate, unsigned int *chan)
{
    struct sio_hdl *hdl;
    struct sio_par par;
    unsigned int c;
    BOOL ret = FALSE;

    flow = flow == eCapture ? eCapture : eRender;

    pthread_mutex_lock(&caps_lock);
    if(!caps[flow].valid){
        hdl = sio_open(sndio_device_name(device), flow == eCapture ? SIO_REC : SIO_PLAY, 1);
        if(hdl){
            if(sio_getpar(hdl, &par)){
                c = flow == eCapture ? par.rchan : par.pchan;
                if(par.rate && c){
                    caps[flow].rate = par.rate;
                    caps[flow].chan = min(c, SNDIO_MAX_CHANNELS);
                    caps[flow].valid = TRUE;
                }
            }
            sio_close(hdl);
        }
    }
    ret = caps[flow].valid;
    if(rate) *rate = caps[flow].rate;
    if(chan) *chan = caps[flow].chan;
    pthread_mutex_unlock(&caps_lock);

    return ret;
}

static NTSTATUS sndio_test_connect(void *args)
{
    struct test_connect_params *params = args;

    if(sndio_probe(NULL, eRender, NULL, NULL)){
        TRACE("Priority_Preferred: sndio device opened\n");
        params->priority = Priority_Preferred;
    }else{
        TRACE("Priority_Unavailable: sio_open failed\n");
        params->priority = Priority_Unavailable;
    }
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_get_endpoint_ids(void *args)
{
    static const WCHAR defaultW[] = {'d','e','f','a','u','l','t',0};
    static const char device[] = "default";
    struct get_endpoint_ids_params *params = args;
    unsigned int offset, needed, name_len, device_len;

    params->default_idx = 0;

    if(params->flow != eRender && params->flow != eCapture){
        params->num = 0;
        params->result = S_OK;
        return STATUS_SUCCESS;
    }

    name_len = ARRAY_SIZE(defaultW);
    device_len = sizeof(device);

    offset = needed = sizeof(*params->endpoints);
    needed += name_len * sizeof(WCHAR) + ((device_len + 1) & ~1);

    if(needed <= params->size){
        params->endpoints->name = offset;
        memcpy((char *)params->endpoints + offset, defaultW, name_len * sizeof(WCHAR));
        offset += name_len * sizeof(WCHAR);
        params->endpoints->device = offset;
        memcpy((char *)params->endpoints + offset, device, device_len);
    }

    params->num = 1;

    if(needed > params->size){
        params->size = needed;
        params->result = HRESULT_FROM_WIN32(ERROR_INSUFFICIENT_BUFFER);
    } else
        params->result = S_OK;

    return STATUS_SUCCESS;
}

static UINT get_channel_mask(unsigned int channels)
{
    switch(channels){
    case 0:
        return 0;
    case 1:
        return KSAUDIO_SPEAKER_MONO;
    case 2:
        return KSAUDIO_SPEAKER_STEREO;
    case 3:
        return KSAUDIO_SPEAKER_STEREO | SPEAKER_LOW_FREQUENCY;
    case 4:
        return KSAUDIO_SPEAKER_QUAD;    /* not _SURROUND */
    case 5:
        return KSAUDIO_SPEAKER_QUAD | SPEAKER_LOW_FREQUENCY;
    case 6:
        return KSAUDIO_SPEAKER_5POINT1; /* not 5POINT1_SURROUND */
    case 7:
        return KSAUDIO_SPEAKER_5POINT1 | SPEAKER_BACK_CENTER;
    case 8:
        return KSAUDIO_SPEAKER_7POINT1_SURROUND; /* Vista deprecates 7POINT1 */
    }
    FIXME("Unknown speaker configuration: %u\n", channels);
    return 0;
}

enum { DMIX_LEFT, DMIX_RIGHT, DMIX_MONO };

/* FL FR FC LFE BL BR FLC FRC BC SL SR TC TFL TFC TFR TBL TBC TBR */
static const BYTE dmix_side[] =
{
    DMIX_LEFT, DMIX_RIGHT, DMIX_MONO, DMIX_MONO, DMIX_LEFT, DMIX_RIGHT,
    DMIX_LEFT, DMIX_RIGHT, DMIX_MONO, DMIX_LEFT, DMIX_RIGHT, DMIX_MONO,
    DMIX_LEFT, DMIX_MONO, DMIX_RIGHT, DMIX_LEFT, DMIX_MONO, DMIX_RIGHT,
};

/* 1 / sqrt(n) */
static const float inv_sqrt[] =
{
    0.0f, 1.0f, 0.70710678f, 0.57735027f, 0.5f,
    0.44721360f, 0.40824829f, 0.37796447f, 0.35355339f,
};
C_ASSERT(ARRAY_SIZE(inv_sqrt) == SNDIO_MAX_CHANNELS + 1);

/* sndiod spreads extra channels round-robin, the center ends up on the left;
 * out = (sum of its side + sum of mono / sqrt(2)) / sqrt(number of both) */
static void sndio_init_downmix(struct sndio_stream *stream, const WAVEFORMATEX *fmt)
{
    const WAVEFORMATEXTENSIBLE *fmtex = (const WAVEFORMATEXTENSIBLE *)fmt;
    BYTE side[SNDIO_MAX_CHANNELS];
    DWORD mask = 0;
    UINT32 c, o, pos = 0, count[2] = { 0, 0 };

    if(fmt->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
        mask = fmtex->dwChannelMask;
    if(!mask)
        mask = get_channel_mask(fmt->nChannels);

    for(c = 0; c < fmt->nChannels; c++, pos++){
        while(pos < ARRAY_SIZE(dmix_side) && !(mask & (1u << pos)))
            pos++;
        side[c] = pos < ARRAY_SIZE(dmix_side) ? dmix_side[pos] : DMIX_MONO;
        for(o = 0; o < 2; o++)
            if(side[c] == o || side[c] == DMIX_MONO)
                count[o]++;
    }

    for(c = 0; c < fmt->nChannels; c++)
        for(o = 0; o < 2; o++){
            if(side[c] == o)
                stream->dmix[o][c] = inv_sqrt[count[o]];
            else if(side[c] == DMIX_MONO)
                stream->dmix[o][c] = inv_sqrt[2] * inv_sqrt[count[o]];
            else
                stream->dmix[o][c] = 0.0f;
        }

    stream->dmix_on = TRUE;
    TRACE("downmixing %u channels (mask %#x) to stereo\n", fmt->nChannels, (unsigned int)mask);
}

static float s32_to_float(INT32 s)
{
    return s / 2147483648.0f;
}

static INT32 float_to_s32(float f)
{
    if(!(f == f))
        return 0; /* NaN */
    if(f >= 1.0f)
        return 0x7fffffff;
    if(f <= -1.0f)
        return -0x7fffffff - 1;
    return f * 2147483648.0f;
}

static float sndio_get_sample(const BYTE *p, UINT32 bits, BOOL is_float)
{
    INT32 s;
    float f;

    if(is_float){
        memcpy(&f, p, sizeof(f));
        return f;
    }
    switch(bits){
    case 8:  s = (UINT32)(p[0] ^ 0x80) << 24; break;
    case 16: s = (UINT32)p[0] << 16 | (UINT32)p[1] << 24; break;
    case 24: s = (UINT32)p[0] << 8 | (UINT32)p[1] << 16 | (UINT32)p[2] << 24; break;
    default: memcpy(&s, p, sizeof(s)); break;
    }
    return s32_to_float(s);
}

/* in sndio's format: as the application's, s32 for float */
static void sndio_put_sample(BYTE *p, UINT32 bits, INT32 s)
{
    switch(bits){
    case 8:  p[0] = (s >> 24) ^ 0x80; break;
    case 16: p[0] = s >> 16; p[1] = s >> 24; break;
    case 24: p[0] = s >> 8; p[1] = s >> 16; p[2] = s >> 24; break;
    default: memcpy(p, &s, sizeof(s)); break;
    }
}

/* sndio has no float: 32-bit float is converted to s32 */
static HRESULT sndio_fmt_to_par(const WAVEFORMATEX *fmt, EDataFlow flow, struct sio_par *par,
                                BOOL *is_float)
{
    const WAVEFORMATEXTENSIBLE *fmtex = (const WAVEFORMATEXTENSIBLE *)fmt;
    BOOL pcm = FALSE, flt = FALSE;

    if(fmt->wFormatTag == WAVE_FORMAT_PCM)
        pcm = TRUE;
    else if(fmt->wFormatTag == WAVE_FORMAT_IEEE_FLOAT)
        flt = TRUE;
    else if(fmt->wFormatTag == WAVE_FORMAT_EXTENSIBLE){
        if(fmt->cbSize < sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX))
            return E_INVALIDARG;
        if(fmtex->Samples.wValidBitsPerSample > fmt->wBitsPerSample)
            return E_INVALIDARG;
        if(IsEqualGUID(&fmtex->SubFormat, &KSDATAFORMAT_SUBTYPE_PCM))
            pcm = TRUE;
        else if(IsEqualGUID(&fmtex->SubFormat, &KSDATAFORMAT_SUBTYPE_IEEE_FLOAT))
            flt = TRUE;
    }

    if(!pcm && !flt)
        return AUDCLNT_E_UNSUPPORTED_FORMAT;

    if(!fmt->nChannels || fmt->nChannels > SNDIO_MAX_CHANNELS || !fmt->nSamplesPerSec)
        return AUDCLNT_E_UNSUPPORTED_FORMAT;

    if(flt){
        if(fmt->wBitsPerSample != 32)
            return AUDCLNT_E_UNSUPPORTED_FORMAT;
    }else if(fmt->wBitsPerSample != 8 && fmt->wBitsPerSample != 16 &&
             fmt->wBitsPerSample != 24 && fmt->wBitsPerSample != 32)
        return AUDCLNT_E_UNSUPPORTED_FORMAT;

    if(fmt->nBlockAlign != fmt->nChannels * fmt->wBitsPerSample / 8)
        return AUDCLNT_E_UNSUPPORTED_FORMAT;

    if(par){
        sio_initpar(par);
        par->bits = fmt->wBitsPerSample;
        par->bps = fmt->wBitsPerSample / 8;
        par->sig = fmt->wBitsPerSample != 8;  /* 8-bit PCM is unsigned on Windows */
        par->le = 1;
        par->msb = 1;
        if(flow == eCapture)
            par->rchan = fmt->nChannels;
        else
            par->pchan = fmt->nChannels;
        par->rate = fmt->nSamplesPerSec;
        par->xrun = SIO_IGNORE;
    }
    if(is_float)
        *is_float = flt;

    return S_OK;
}

static WAVEFORMATEXTENSIBLE *clone_format(const WAVEFORMATEX *fmt)
{
    WAVEFORMATEXTENSIBLE *ret;
    size_t size;

    if(fmt->wFormatTag == WAVE_FORMAT_EXTENSIBLE)
        size = sizeof(WAVEFORMATEXTENSIBLE);
    else
        size = sizeof(WAVEFORMATEX);

    /* always allocate the larger struct, callers cast the result to it */
    ret = calloc(1, sizeof(*ret));
    if(!ret)
        return NULL;

    memcpy(ret, fmt, size);

    ret->Format.cbSize = size - sizeof(WAVEFORMATEX);

    return ret;
}

static void sndio_onmove_cb(void *arg, int delta)
{
    struct sndio_stream *stream = arg;

    if(delta > 0)
        stream->played_frames += delta;
}

static NTSTATUS sndio_create_stream(void *args)
{
    struct create_stream_params *params = args;
    WAVEFORMATEXTENSIBLE *fmtex;
    struct sndio_stream *stream;
    struct sio_par par;
    unsigned int dev_chan;
    BOOL is_float;
    SIZE_T size;
    int nfds;

    if(params->flow != eRender && params->flow != eCapture){
        params->result = E_INVALIDARG;
        return STATUS_SUCCESS;
    }

    if(params->share == AUDCLNT_SHAREMODE_EXCLUSIVE){
        params->result = AUDCLNT_E_EXCLUSIVE_MODE_NOT_ALLOWED;
        return STATUS_SUCCESS;
    }

    params->result = sndio_fmt_to_par(params->fmt, params->flow, &par, &is_float);
    if(FAILED(params->result))
        return STATUS_SUCCESS;

    stream = calloc(1, sizeof(*stream));
    if(!stream){
        params->result = E_OUTOFMEMORY;
        return STATUS_SUCCESS;
    }

    pthread_mutex_init(&stream->lock, NULL);
    stream->flow = params->flow;
    stream->share = params->share;
    stream->flags = params->flags;
    stream->is_float = is_float;
    stream->volume = SIO_MAXVOL;

    stream->period = params->period;
    stream->period_frames = muldiv(params->fmt->nSamplesPerSec, params->period, 10000000);
    if((int)stream->period_frames <= 0){
        params->result = E_INVALIDARG;
        goto exit;
    }

    stream->bpf = params->fmt->nBlockAlign;
    if(params->flow == eRender && params->fmt->nChannels > 2 &&
       sndio_probe(params->device, eRender, NULL, &dev_chan) && dev_chan == 2){
        sndio_init_downmix(stream, params->fmt);
        par.pchan = 2;
        stream->bpf = 2 * params->fmt->wBitsPerSample / 8;
    }

    stream->hdl = sio_open(sndio_device_name(params->device),
                           params->flow == eCapture ? SIO_REC : SIO_PLAY, 1);
    if(!stream->hdl){
        WARN("Unable to open device %s\n", params->device);
        params->result = AUDCLNT_E_DEVICE_INVALIDATED;
        goto exit;
    }

    /* playback starts once appbufsz frames are queued */
    par.round = stream->period_frames;
    par.appbufsz = 3 * stream->period_frames;

    if(!sio_setpar(stream->hdl, &par) || !sio_getpar(stream->hdl, &stream->par)){
        WARN("sio_setpar/sio_getpar failed\n");
        params->result = AUDCLNT_E_UNSUPPORTED_FORMAT;
        goto exit;
    }

    if(stream->par.bits != par.bits || stream->par.bps != par.bps ||
       stream->par.sig != par.sig ||
       (params->flow == eRender && stream->par.pchan != par.pchan) ||
       (params->flow == eCapture && stream->par.rchan != par.rchan) ||
       stream->par.rate != par.rate ||
       (par.bps > 1 && stream->par.le != par.le) ||
       !stream->par.round || !stream->par.bufsz){
        WARN("device refused format: got bits %u bps %u sig %u le %u pchan %u rchan %u rate %u\n",
             stream->par.bits, stream->par.bps, stream->par.sig, stream->par.le,
             stream->par.pchan, stream->par.rchan, stream->par.rate);
        params->result = AUDCLNT_E_UNSUPPORTED_FORMAT;
        goto exit;
    }

    TRACE("sndio: %s rate %u chan %u bits %u round %u appbufsz %u bufsz %u\n",
          params->flow == eCapture ? "rec" : "play", stream->par.rate,
          params->flow == eCapture ? stream->par.rchan : stream->par.pchan, stream->par.bits,
          stream->par.round, stream->par.appbufsz, stream->par.bufsz);

    nfds = sio_nfds(stream->hdl);
    if(nfds <= 0 || !(stream->pfds = calloc(nfds, sizeof(*stream->pfds)))){
        params->result = E_OUTOFMEMORY;
        goto exit;
    }

    /* sio_onmove() may come one device block apart */
    stream->stall_limit = 3 + 2 * ((stream->par.round + stream->period_frames - 1) / stream->period_frames);

    sio_onmove(stream->hdl, sndio_onmove_cb, stream);

    /* started once: Stop just stops feeding it; capture starts on the first Start */
    if(params->flow == eRender && !sio_start(stream->hdl)){
        WARN("sio_start failed\n");
        params->result = E_FAIL;
        goto exit;
    }

    fmtex = clone_format(params->fmt);
    if(!fmtex){
        params->result = E_OUTOFMEMORY;
        goto exit;
    }
    stream->fmt = &fmtex->Format;

    stream->bufsize_frames = muldiv(params->duration, params->fmt->nSamplesPerSec, 10000000);
    if((int)stream->bufsize_frames <= 0){
        params->result = E_INVALIDARG;
        goto exit;
    }
    size = stream->bufsize_frames * params->fmt->nBlockAlign;
    if(NtAllocateVirtualMemory(GetCurrentProcess(), (void **)&stream->local_buffer, zero_bits,
                               &size, MEM_COMMIT, PAGE_READWRITE)){
        params->result = E_OUTOFMEMORY;
        goto exit;
    }

exit:
    if(FAILED(params->result)){
        if(stream->hdl)
            sio_close(stream->hdl);
        if(stream->local_buffer){
            size = 0;
            NtFreeVirtualMemory(GetCurrentProcess(), (void **)&stream->local_buffer, &size, MEM_RELEASE);
        }
        pthread_mutex_destroy(&stream->lock);
        free(stream->pfds);
        free(stream->fmt);
        free(stream);
    }else{
        *params->channel_count = params->fmt->nChannels;
        *params->stream = (stream_handle)(UINT_PTR)stream;
    }

    return STATUS_SUCCESS;
}

static NTSTATUS sndio_release_stream(void *args)
{
    struct release_stream_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);
    SIZE_T size;

    if(stream->timer_thread){
        sndio_lock(stream);
        stream->please_quit = TRUE;
        sndio_unlock(stream);
        NtWaitForSingleObject(stream->timer_thread, FALSE, NULL);
        NtClose(stream->timer_thread);
    }

    sio_close(stream->hdl);
    if(stream->local_buffer){
        size = 0;
        NtFreeVirtualMemory(GetCurrentProcess(), (void **)&stream->local_buffer, &size, MEM_RELEASE);
    }
    if(stream->tmp_buffer){
        size = 0;
        NtFreeVirtualMemory(GetCurrentProcess(), (void **)&stream->tmp_buffer, &size, MEM_RELEASE);
    }
    free(stream->pfds);
    free(stream->fmt);
    pthread_mutex_destroy(&stream->lock);
    free(stream);

    params->result = S_OK;
    return STATUS_SUCCESS;
}

static BYTE sndio_silence_byte(const struct sndio_stream *stream)
{
    return stream->fmt->wBitsPerSample == 8 ? 128 : 0;
}

static void silence_buffer(struct sndio_stream *stream, BYTE *buffer, UINT32 frames)
{
    memset(buffer, sndio_silence_byte(stream), frames * stream->fmt->nBlockAlign);
}

static BOOL sndio_flush_owed(struct sndio_stream *stream)
{
    BYTE buf[SNDIO_MAX_CHANNELS * 4];
    size_t n;

    memset(buf, sndio_silence_byte(stream), sizeof(buf));
    while(stream->pad_owed_bytes){
        n = sio_write(stream->hdl, buf, min(stream->pad_owed_bytes, sizeof(buf)));
        if(!n)
            return FALSE;
        stream->pad_owed_bytes -= n;
    }
    return TRUE;
}

static void sndio_write_silence(struct sndio_stream *stream, UINT32 frames)
{
    const UINT32 bpf = stream->bpf;
    size_t todo = (size_t)frames * bpf, total = todo, chunk, n;
    BYTE buf[4096];

    if(!sndio_flush_owed(stream))
        return;

    memset(buf, sndio_silence_byte(stream), sizeof(buf));
    while(todo){
        chunk = min(todo, sizeof(buf));
        n = sio_write(stream->hdl, buf, chunk);
        todo -= n;
        if(n < chunk)
            break;
    }

    total -= todo;
    stream->sent_frames += (total + bpf - 1) / bpf;
    stream->pad_owed_bytes = (bpf - total % bpf) % bpf;
}

static void sndio_process_events(struct sndio_stream *stream)
{
    int nfds;

    if(stream->dead)
        return;

    nfds = sio_pollfd(stream->hdl, stream->pfds, stream->flow == eCapture ? POLLIN : POLLOUT);
    if(nfds > 0 && poll(stream->pfds, nfds, 0) < 0)
        return;
    sio_revents(stream->hdl, stream->pfds);

    if(sio_eof(stream->hdl)){
        ERR("sndio device lost, stream is now silent\n");
        stream->dead = TRUE;
    }
}

static void sndio_write_data(struct sndio_stream *stream)
{
    const UINT32 bpf = stream->bpf;
    UINT32 chunk_frames, done_frames;
    size_t todo, n;
    BYTE *buf;

    if(stream->dead){
        /* keep consuming so that the application does not hang */
        stream->lcl_offs_frames = (stream->lcl_offs_frames + stream->held_frames) % stream->bufsize_frames;
        stream->held_frames = 0;
        stream->partial_bytes = 0;
        return;
    }

    if(!sndio_flush_owed(stream))
        return;

    /*        vvvvvv - held_frames
     * [--xxxxxxxxxx]
     *        ^ - lcl_offs_frames
     */
    while(stream->held_frames){
        chunk_frames = min(stream->held_frames, stream->bufsize_frames - stream->lcl_offs_frames);
        buf = stream->local_buffer + stream->lcl_offs_frames * bpf;

        if(stream->mute)
            memset(buf, sndio_silence_byte(stream), chunk_frames * bpf);

        todo = (size_t)chunk_frames * bpf - stream->partial_bytes;
        n = sio_write(stream->hdl, buf + stream->partial_bytes, todo);
        if(!n){
            if(sio_eof(stream->hdl)){
                ERR("sndio device lost, stream is now silent\n");
                stream->dead = TRUE;
            }
            break;
        }

        n += stream->partial_bytes;
        done_frames = n / bpf;
        stream->partial_bytes = n % bpf;

        stream->lcl_offs_frames = (stream->lcl_offs_frames + done_frames) % stream->bufsize_frames;
        stream->held_frames -= done_frames;
        stream->sent_frames += done_frames;
        stream->data_end_frames = stream->sent_frames;

        if(done_frames < chunk_frames)
            break;
    }
}

/* reads up to frames whole frames into dst, a partial frame is kept in carry */
static UINT32 sndio_read_frames(struct sndio_stream *stream, BYTE *dst, UINT32 frames)
{
    const UINT32 bpf = stream->fmt->nBlockAlign;
    UINT32 done = 0, rem;
    size_t n;

    if(stream->carry_bytes){
        n = sio_read(stream->hdl, stream->carry + stream->carry_bytes, bpf - stream->carry_bytes);
        stream->carry_bytes += n;
        if(stream->carry_bytes < bpf)
            return 0;
        memcpy(dst, stream->carry, bpf);
        stream->carry_bytes = 0;
        done = 1;
    }

    while(done < frames){
        n = sio_read(stream->hdl, dst + done * bpf, (size_t)(frames - done) * bpf);
        if(!n)
            break;
        done += n / bpf;
        rem = n % bpf;
        if(rem){
            memcpy(stream->carry, dst + done * bpf, rem);
            stream->carry_bytes = rem;
            break;
        }
    }
    return done;
}

static void sndio_convert_s32(struct sndio_stream *stream, UINT32 offs_frames, UINT32 frames)
{
    BYTE *p = stream->local_buffer + offs_frames * stream->fmt->nBlockAlign;
    UINT32 i, count = frames * stream->fmt->nChannels;

    for(i = 0; i < count; i++, p += sizeof(float)){
        INT32 s;
        float f;

        memcpy(&s, p, sizeof(s));
        f = s32_to_float(s);
        memcpy(p, &f, sizeof(f));
    }
}

/* keeps what fits while started, drops the rest so that nothing stale is
 * returned after a Start or an overflow */
static void sndio_read_data(struct sndio_stream *stream)
{
    const UINT32 bpf = stream->fmt->nBlockAlign;
    UINT32 pos, frames, done;
    BYTE buf[4096];

    if(stream->dead){
        if(stream->playing){
            frames = min(stream->period_frames, stream->bufsize_frames - stream->held_frames);
            while(frames){
                pos = (stream->lcl_offs_frames + stream->held_frames) % stream->bufsize_frames;
                done = min(frames, stream->bufsize_frames - pos);
                silence_buffer(stream, stream->local_buffer + pos * bpf, done);
                stream->held_frames += done;
                frames -= done;
            }
        }
        return;
    }

    for(;;){
        if(stream->playing && stream->held_frames < stream->bufsize_frames){
            pos = (stream->lcl_offs_frames + stream->held_frames) % stream->bufsize_frames;
            frames = min(stream->bufsize_frames - pos, stream->bufsize_frames - stream->held_frames);
            done = sndio_read_frames(stream, stream->local_buffer + pos * bpf, frames);
            if(stream->is_float)
                sndio_convert_s32(stream, pos, done);
            stream->held_frames += done;
        }else{
            frames = sizeof(buf) / bpf;
            done = sndio_read_frames(stream, buf, frames);
        }
        if(done < frames)
            break;
    }

    if(sio_eof(stream->hdl)){
        ERR("sndio device lost, stream is now silent\n");
        stream->dead = TRUE;
    }
}

/* sndio starts once its buffer is full and plays whole blocks only: push a
 * short sound out with silence */
static void sndio_check_stall(struct sndio_stream *stream)
{
    UINT64 queued = stream->sent_frames > stream->played_frames ?
        stream->sent_frames - stream->played_frames : 0;
    UINT32 frames;

    if(!stream->dead && !stream->held_frames && queued &&
       stream->played_frames == stream->last_played_frames){
        if(++stream->stall_ticks >= stream->stall_limit){
            if(!stream->played_frames && stream->par.bufsz > queued)
                frames = stream->par.bufsz - queued;
            else
                frames = (queued + stream->par.round - 1) / stream->par.round * stream->par.round;
            TRACE("stalled with %u frames queued, padding with %u frames\n", (UINT32)queued, frames);
            sndio_write_silence(stream, frames);
            stream->stall_ticks = 0;
        }
    }else
        stream->stall_ticks = 0;

    stream->last_played_frames = stream->played_frames;
}

static void sndio_timer_loop(void *args)
{
    struct sndio_stream *stream = args;
    LARGE_INTEGER delay, now, next;
    int adjust;

    sndio_lock(stream);

    delay.QuadPart = -stream->period;
    NtQueryPerformanceCounter(&now, NULL);
    next.QuadPart = now.QuadPart + stream->period;

    while(!stream->please_quit){
        sndio_process_events(stream);
        if(stream->flow == eCapture)
            sndio_read_data(stream);
        else if(stream->playing){
            if(stream->held_frames)
                sndio_write_data(stream);
            sndio_check_stall(stream);
        }
        if(stream->event)
            NtSetEvent(stream->event, NULL);
        sndio_unlock(stream);

        NtDelayExecution(FALSE, &delay);

        sndio_lock(stream);
        NtQueryPerformanceCounter(&now, NULL);
        adjust = next.QuadPart - now.QuadPart;
        if(adjust > stream->period / 2)
            adjust = stream->period / 2;
        else if(adjust < -stream->period / 2)
            adjust = -stream->period / 2;
        delay.QuadPart = -(stream->period + adjust);
        next.QuadPart += stream->period;
    }

    sndio_unlock(stream);
}

static NTSTATUS sndio_start(void *args)
{
    struct start_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);
    static const WCHAR name[] = {'a','u','d','i','o','_','c','l','i','e','n','t','_','t','i','m','e','r',0};

    sndio_lock(stream);

    if((stream->flags & AUDCLNT_STREAMFLAGS_EVENTCALLBACK) && !stream->event)
        return sndio_unlock_result(stream, &params->result, AUDCLNT_E_EVENTHANDLE_NOT_SET);

    if(stream->playing)
        return sndio_unlock_result(stream, &params->result, AUDCLNT_E_NOT_STOPPED);

    if(!stream->timer_thread && stream->flow == eCapture && !sio_start(stream->hdl)){
        WARN("sio_start failed\n");
        return sndio_unlock_result(stream, &params->result, AUDCLNT_E_DEVICE_INVALIDATED);
    }

    stream->playing = TRUE;
    stream->stall_ticks = 0;
    if (!stream->timer_thread) create_unix_thread( &stream->timer_thread, name, sndio_timer_loop, stream );

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static NTSTATUS sndio_stop(void *args)
{
    struct stop_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);

    sndio_lock(stream);

    if(!stream->playing)
        return sndio_unlock_result(stream, &params->result, S_FALSE);

    stream->playing = FALSE;

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static NTSTATUS sndio_reset(void *args)
{
    struct reset_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);

    sndio_lock(stream);

    if(stream->playing)
        return sndio_unlock_result(stream, &params->result, AUDCLNT_E_NOT_STOPPED);

    if(stream->getbuf_last)
        return sndio_unlock_result(stream, &params->result, AUDCLNT_E_BUFFER_OPERATION_PENDING);

    if(stream->flow == eCapture){
        stream->written_frames += stream->held_frames;
    }else{
        if(stream->partial_bytes){
            /* complete a half sent frame with silence */
            stream->pad_owed_bytes = stream->bpf - stream->partial_bytes;
            stream->partial_bytes = 0;
            stream->sent_frames++;
        }
        stream->written_frames = 0;
        stream->last_pos_frames = 0;
    }
    stream->held_frames = 0;
    stream->lcl_offs_frames = 0;

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static NTSTATUS sndio_get_render_buffer(void *args)
{
    struct get_render_buffer_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);
    UINT32 write_pos, frames = params->frames;
    BYTE **data = params->data;
    SIZE_T size;

    sndio_lock(stream);

    if(stream->getbuf_last)
        return sndio_unlock_result(stream, &params->result, AUDCLNT_E_OUT_OF_ORDER);

    if(!frames)
        return sndio_unlock_result(stream, &params->result, S_OK);

    if(stream->held_frames + frames > stream->bufsize_frames)
        return sndio_unlock_result(stream, &params->result, AUDCLNT_E_BUFFER_TOO_LARGE);

    write_pos =
        (stream->lcl_offs_frames + stream->held_frames) % stream->bufsize_frames;
    if(write_pos + frames > stream->bufsize_frames || stream->dmix_on){
        if(stream->tmp_buffer_frames < frames){
            if(stream->tmp_buffer){
                size = 0;
                NtFreeVirtualMemory(GetCurrentProcess(), (void **)&stream->tmp_buffer, &size, MEM_RELEASE);
                stream->tmp_buffer = NULL;
            }
            size = frames * stream->fmt->nBlockAlign;
            if(NtAllocateVirtualMemory(GetCurrentProcess(), (void **)&stream->tmp_buffer, zero_bits,
                                       &size, MEM_COMMIT, PAGE_READWRITE)){
                stream->tmp_buffer_frames = 0;
                return sndio_unlock_result(stream, &params->result, E_OUTOFMEMORY);
            }
            stream->tmp_buffer_frames = frames;
        }
        *data = stream->tmp_buffer;
        stream->getbuf_last = -frames;
    }else{
        *data = stream->local_buffer + write_pos * stream->fmt->nBlockAlign;
        stream->getbuf_last = frames;
    }

    silence_buffer(stream, *data, frames);

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static void sndio_wrap_buffer(struct sndio_stream *stream, BYTE *buffer, UINT32 written_frames)
{
    UINT32 write_offs_frames =
        (stream->lcl_offs_frames + stream->held_frames) % stream->bufsize_frames;
    UINT32 write_offs_bytes = write_offs_frames * stream->fmt->nBlockAlign;
    UINT32 chunk_frames = stream->bufsize_frames - write_offs_frames;
    UINT32 chunk_bytes = chunk_frames * stream->fmt->nBlockAlign;
    UINT32 written_bytes = written_frames * stream->fmt->nBlockAlign;

    if(written_bytes <= chunk_bytes){
        memcpy(stream->local_buffer + write_offs_bytes, buffer, written_bytes);
    }else{
        memcpy(stream->local_buffer + write_offs_bytes, buffer, chunk_bytes);
        memcpy(stream->local_buffer, buffer + chunk_bytes,
                written_bytes - chunk_bytes);
    }
}

static void sndio_convert_float(struct sndio_stream *stream, UINT32 offs_frames, UINT32 frames)
{
    const UINT32 channels = stream->fmt->nChannels;
    UINT32 first = min(frames, stream->bufsize_frames - offs_frames);
    UINT32 pass, count, i;
    BYTE *p;

    for(pass = 0; pass < 2; pass++){
        p = stream->local_buffer + (pass ? 0 : offs_frames * channels * sizeof(float));
        count = (pass ? frames - first : first) * channels;
        for(i = 0; i < count; i++, p += sizeof(float)){
            float f;
            INT32 s;

            memcpy(&f, p, sizeof(f));
            s = float_to_s32(f);
            memcpy(p, &s, sizeof(s));
        }
    }
}

static void sndio_downmix(struct sndio_stream *stream, const BYTE *src, UINT32 frames)
{
    const UINT32 in = stream->fmt->nChannels, bits = stream->fmt->wBitsPerSample;
    const UINT32 bps = bits / 8;
    UINT32 pos = (stream->lcl_offs_frames + stream->held_frames) % stream->bufsize_frames;
    UINT32 i, c;
    float l, r, v;
    BYTE *dst;

    for(i = 0; i < frames; i++){
        for(l = r = 0.0f, c = 0; c < in; c++, src += bps){
            v = sndio_get_sample(src, bits, stream->is_float);
            l += stream->dmix[0][c] * v;
            r += stream->dmix[1][c] * v;
        }
        dst = stream->local_buffer + pos * stream->bpf;
        sndio_put_sample(dst, bits, float_to_s32(l));
        sndio_put_sample(dst + bps, bits, float_to_s32(r));
        if(++pos == stream->bufsize_frames)
            pos = 0;
    }
}

static NTSTATUS sndio_release_render_buffer(void *args)
{
    struct release_render_buffer_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);
    UINT32 written_frames = params->written_frames;
    UINT flags = params->flags;
    BYTE *buffer;

    sndio_lock(stream);

    if(!written_frames){
        stream->getbuf_last = 0;
        return sndio_unlock_result(stream, &params->result, S_OK);
    }

    if(!stream->getbuf_last)
        return sndio_unlock_result(stream, &params->result, AUDCLNT_E_OUT_OF_ORDER);

    if(written_frames > (stream->getbuf_last >= 0 ? stream->getbuf_last : -stream->getbuf_last))
        return sndio_unlock_result(stream, &params->result, AUDCLNT_E_INVALID_SIZE);

    if(stream->getbuf_last >= 0)
        buffer = stream->local_buffer + stream->fmt->nBlockAlign *
          ((stream->lcl_offs_frames + stream->held_frames) % stream->bufsize_frames);
    else
        buffer = stream->tmp_buffer;

    if(flags & AUDCLNT_BUFFERFLAGS_SILENT)
        silence_buffer(stream, buffer, written_frames);

    if(stream->dmix_on)
        sndio_downmix(stream, buffer, written_frames);
    else{
        if(stream->getbuf_last < 0)
            sndio_wrap_buffer(stream, buffer, written_frames);
        if(stream->is_float)
            sndio_convert_float(stream,
                    (stream->lcl_offs_frames + stream->held_frames) % stream->bufsize_frames,
                    written_frames);
    }

    stream->held_frames += written_frames;
    stream->written_frames += written_frames;
    stream->getbuf_last = 0;

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static NTSTATUS sndio_get_capture_buffer(void *args)
{
    struct get_capture_buffer_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);
    const UINT32 bpf = stream->fmt->nBlockAlign;
    UINT32 frames, chunk_bytes;
    SIZE_T size;

    sndio_lock(stream);

    if(stream->getbuf_last)
        return sndio_unlock_result(stream, &params->result, AUDCLNT_E_OUT_OF_ORDER);

    if(stream->held_frames < stream->period_frames){
        *params->frames = 0;
        return sndio_unlock_result(stream, &params->result, AUDCLNT_S_BUFFER_EMPTY);
    }

    frames = stream->period_frames;

    if(stream->lcl_offs_frames + frames > stream->bufsize_frames){
        if(stream->tmp_buffer_frames < frames){
            if(stream->tmp_buffer){
                size = 0;
                NtFreeVirtualMemory(GetCurrentProcess(), (void **)&stream->tmp_buffer, &size, MEM_RELEASE);
                stream->tmp_buffer = NULL;
            }
            size = frames * bpf;
            if(NtAllocateVirtualMemory(GetCurrentProcess(), (void **)&stream->tmp_buffer, zero_bits,
                                       &size, MEM_COMMIT, PAGE_READWRITE)){
                stream->tmp_buffer_frames = 0;
                return sndio_unlock_result(stream, &params->result, E_OUTOFMEMORY);
            }
            stream->tmp_buffer_frames = frames;
        }
        chunk_bytes = (stream->bufsize_frames - stream->lcl_offs_frames) * bpf;
        memcpy(stream->tmp_buffer, stream->local_buffer + stream->lcl_offs_frames * bpf, chunk_bytes);
        memcpy(stream->tmp_buffer + chunk_bytes, stream->local_buffer, frames * bpf - chunk_bytes);
        *params->data = stream->tmp_buffer;
    }else
        *params->data = stream->local_buffer + stream->lcl_offs_frames * bpf;

    stream->getbuf_last = frames;
    *params->frames = frames;
    *params->flags = 0;

    if(params->devpos)
        *params->devpos = stream->written_frames;
    if(params->qpcpos){
        LARGE_INTEGER stamp;
        NtQueryPerformanceCounter(&stamp, NULL);
        *params->qpcpos = stamp.QuadPart;
    }

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static NTSTATUS sndio_release_capture_buffer(void *args)
{
    struct release_capture_buffer_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);
    UINT32 done = params->done;

    sndio_lock(stream);

    if(!done){
        stream->getbuf_last = 0;
        return sndio_unlock_result(stream, &params->result, S_OK);
    }

    if(!stream->getbuf_last)
        return sndio_unlock_result(stream, &params->result, AUDCLNT_E_OUT_OF_ORDER);

    if(stream->getbuf_last != done)
        return sndio_unlock_result(stream, &params->result, AUDCLNT_E_INVALID_SIZE);

    stream->written_frames += done;
    stream->held_frames -= done;
    stream->lcl_offs_frames = (stream->lcl_offs_frames + done) % stream->bufsize_frames;
    stream->getbuf_last = 0;

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static NTSTATUS sndio_is_format_supported(void *args)
{
    struct is_format_supported_params *params = args;

    if(params->flow != eRender && params->flow != eCapture)
        params->result = AUDCLNT_E_UNSUPPORTED_FORMAT;
    else if(params->share == AUDCLNT_SHAREMODE_EXCLUSIVE)
        params->result = AUDCLNT_E_EXCLUSIVE_MODE_NOT_ALLOWED;
    else
        params->result = sndio_fmt_to_par(params->fmt_in, params->flow, NULL, NULL);

    return STATUS_SUCCESS;
}

static NTSTATUS sndio_get_mix_format(void *args)
{
    struct get_mix_format_params *params = args;
    WAVEFORMATEXTENSIBLE *fmt = params->fmt;
    unsigned int rate, pchan;

    /* 48000 Hz stereo if the device cannot be opened */
    sndio_probe(params->device, params->flow, &rate, &pchan);

    fmt->Format.wFormatTag = WAVE_FORMAT_EXTENSIBLE;
    fmt->Format.wBitsPerSample = 16;
    fmt->SubFormat = KSDATAFORMAT_SUBTYPE_PCM;
    fmt->Format.nChannels = pchan;
    fmt->dwChannelMask = get_channel_mask(fmt->Format.nChannels);
    fmt->Format.nSamplesPerSec = rate;
    fmt->Format.nBlockAlign = (fmt->Format.wBitsPerSample *
            fmt->Format.nChannels) / 8;
    fmt->Format.nAvgBytesPerSec = fmt->Format.nSamplesPerSec *
        fmt->Format.nBlockAlign;

    fmt->Samples.wValidBitsPerSample = fmt->Format.wBitsPerSample;
    fmt->Format.cbSize = sizeof(WAVEFORMATEXTENSIBLE) - sizeof(WAVEFORMATEX);

    params->result = S_OK;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_get_device_period(void *args)
{
    struct get_device_period_params *params = args;

    if (params->def_period)
        *params->def_period = def_period;
    if (params->min_period)
        *params->min_period = min_period;

    params->result = S_OK;

    return STATUS_SUCCESS;
}

static NTSTATUS sndio_get_buffer_size(void *args)
{
    struct get_buffer_size_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);

    sndio_lock(stream);

    *params->frames = stream->bufsize_frames;

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static NTSTATUS sndio_get_latency(void *args)
{
    struct get_latency_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);

    sndio_lock(stream);

    *params->latency = stream->period +
        (REFERENCE_TIME)stream->par.bufsz * 10000000 / stream->par.rate;

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static NTSTATUS sndio_get_current_padding(void *args)
{
    struct get_current_padding_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);

    sndio_lock(stream);

    *params->padding = stream->held_frames;

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static NTSTATUS sndio_get_next_packet_size(void *args)
{
    struct get_next_packet_size_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);
    UINT32 *frames = params->frames;

    sndio_lock(stream);

    *frames = stream->held_frames < stream->period_frames ? 0 : stream->period_frames;

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static NTSTATUS sndio_get_frequency(void *args)
{
    struct get_frequency_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);
    UINT64 *freq = params->freq;

    sndio_lock(stream);

    if(stream->share == AUDCLNT_SHAREMODE_SHARED)
        *freq = (UINT64)stream->fmt->nSamplesPerSec * stream->fmt->nBlockAlign;
    else
        *freq = stream->fmt->nSamplesPerSec;

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static NTSTATUS sndio_get_position(void *args)
{
    struct get_position_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);
    UINT64 *pos = params->pos, *qpctime = params->qpctime;
    UINT64 queued;

    if (params->device) {
        FIXME("Device position reporting not implemented\n");
        params->result = E_NOTIMPL;
        return STATUS_SUCCESS;
    }

    sndio_lock(stream);

    if(stream->flow == eCapture)
        *pos = stream->written_frames + stream->held_frames;
    else{
        /* minus what sndio has not played yet, padding excluded */
        queued = stream->data_end_frames > stream->played_frames ?
            stream->data_end_frames - stream->played_frames : 0;
        *pos = stream->written_frames - stream->held_frames;
        *pos -= min(*pos, queued);
    }
    if(*pos < stream->last_pos_frames)
        *pos = stream->last_pos_frames;

    stream->last_pos_frames = *pos;

    TRACE("returning: %s\n", wine_dbgstr_longlong(*pos));
    if(stream->share == AUDCLNT_SHAREMODE_SHARED)
        *pos *= stream->fmt->nBlockAlign;

    if(qpctime){
        LARGE_INTEGER stamp;
        NtQueryPerformanceCounter(&stamp, NULL);
        *qpctime = stamp.QuadPart;
    }

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static NTSTATUS sndio_set_volumes(void *args)
{
    struct set_volumes_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);
    unsigned int vol;
    float level = 0.0f;
    UINT16 i;

    /* one volume per stream: average of the channels */
    for(i = 0; i < stream->fmt->nChannels; ++i)
        level += params->volumes[i] * params->session_volumes[i];
    level = level / stream->fmt->nChannels * params->master_volume;

    if(!(level > 0.0f))
        vol = 0;
    else if(level >= 1.0f)
        vol = SIO_MAXVOL;
    else
        vol = (unsigned int)(level * SIO_MAXVOL + 0.5f);

    sndio_lock(stream);
    stream->mute = !params->master_volume;
    if(stream->flow == eRender && vol != stream->volume && !stream->dead){
        if(!sio_setvol(stream->hdl, vol))
            WARN("sio_setvol failed\n");
        stream->volume = vol;
    }
    sndio_unlock(stream);

    return STATUS_SUCCESS;
}

static NTSTATUS sndio_set_event_handle(void *args)
{
    struct set_event_handle_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);

    sndio_lock(stream);

    if(!(stream->flags & AUDCLNT_STREAMFLAGS_EVENTCALLBACK))
        return sndio_unlock_result(stream, &params->result, AUDCLNT_E_EVENTHANDLE_NOT_EXPECTED);

    if (stream->event){
        FIXME("called twice\n");
        return sndio_unlock_result(stream, &params->result, HRESULT_FROM_WIN32(ERROR_INVALID_NAME));
    }

    stream->event = params->event;

    return sndio_unlock_result(stream, &params->result, S_OK);
}

static NTSTATUS sndio_is_started(void *args)
{
    struct is_started_params *params = args;
    struct sndio_stream *stream = handle_get_stream(params->stream);

    sndio_lock(stream);

    return sndio_unlock_result(stream, &params->result, stream->playing ? S_OK : S_FALSE);
}

static NTSTATUS sndio_get_prop_value(void *args)
{
    static const GUID PKEY_AudioEndpoint_GUID = {
        0x1da5d803, 0xd492, 0x4edd, {0x8c, 0x23, 0xe0, 0xc0, 0xff, 0xee, 0x7f, 0x0e}
    };
    struct get_prop_value_params *params = args;
    unsigned int chan;

    /* winecfg shows quad without PhysicalSpeakers */
    if(params->flow == eRender && IsEqualGUID(&params->prop->fmtid, &PKEY_AudioEndpoint_GUID) &&
       params->prop->pid == 3 && sndio_probe(params->device, eRender, NULL, &chan)){
        params->value->vt = VT_UI4;
        params->value->ulVal = get_channel_mask(chan);
        params->result = S_OK;
        return STATUS_SUCCESS;
    }

    params->result = E_NOTIMPL;

    return STATUS_SUCCESS;
}

static pthread_mutex_t midi_lock = PTHREAD_MUTEX_INITIALIZER;
static struct mio_hdl *midi_hdl;
static MIDIOPENDESC midi_desc;
static UINT midi_flags;
static BYTE midi_status;

static NTSTATUS sndio_midi_init(void *args)
{
    struct midi_init_params *params = args;

    *params->err = DRV_SUCCESS;
    return STATUS_SUCCESS;
}

static void midi_out_notify(struct notify_context *notify, WORD msg, UINT_PTR param_1)
{
    notify->send_notify = TRUE;
    notify->dev_id = 0;
    notify->msg = msg;
    notify->param_1 = param_1;
    notify->param_2 = 0;
    notify->callback = midi_desc.dwCallback;
    notify->flags = midi_flags;
    notify->device = midi_desc.hMidi;
    notify->instance = midi_desc.dwInstance;
}

static UINT midi_out_open(MIDIOPENDESC *desc, UINT flags, struct notify_context *notify)
{
    if(!desc)
        return MMSYSERR_INVALPARAM;
    if(midi_hdl)
        return MMSYSERR_ALLOCATED;
    if(flags & ~CALLBACK_TYPEMASK)
        return MMSYSERR_INVALFLAG;

    midi_hdl = mio_open(MIO_PORTANY, MIO_OUT, 0);
    if(!midi_hdl){
        WARN("Unable to open MIDI port\n");
        return MIDIERR_NODEVICE;
    }

    midi_desc = *desc;
    midi_flags = HIWORD(flags & CALLBACK_TYPEMASK);
    midi_status = 0;
    midi_out_notify(notify, MOM_OPEN, 0);
    return MMSYSERR_NOERROR;
}

static UINT midi_out_close(struct notify_context *notify)
{
    if(!midi_hdl)
        return MMSYSERR_ERROR;

    mio_close(midi_hdl);
    midi_hdl = NULL;
    midi_out_notify(notify, MOM_CLOSE, 0);
    return MMSYSERR_NOERROR;
}

static UINT midi_msg_len(BYTE status)
{
    switch(status >> 4){
    case 0xc:
    case 0xd:
        return 2;
    case 0xf:
        return status == 0xf2 ? 3 : (status == 0xf1 || status == 0xf3) ? 2 : 1;
    default:
        return 3;
    }
}

static UINT midi_out_data(UINT data)
{
    BYTE buf[3] = { data, data >> 8, data >> 16 };

    if(!midi_hdl)
        return MIDIERR_NODEVICE;

    /* always send the status byte */
    if(buf[0] & 0x80){
        if(buf[0] < 0xf8)
            midi_status = buf[0] < 0xf0 ? buf[0] : 0;
        mio_write(midi_hdl, buf, midi_msg_len(buf[0]));
    }else if(midi_status){
        BYTE msg[3] = { midi_status, buf[0], buf[1] };
        mio_write(midi_hdl, msg, midi_msg_len(midi_status));
    }
    return MMSYSERR_NOERROR;
}

static UINT midi_out_long_data(MIDIHDR *hdr, struct notify_context *notify)
{
    if(!midi_hdl)
        return MIDIERR_NODEVICE;
    if(!hdr || !hdr->lpData || !(hdr->dwFlags & MHDR_PREPARED))
        return MIDIERR_UNPREPARED;
    if(hdr->dwFlags & MHDR_INQUEUE)
        return MIDIERR_STILLPLAYING;

    mio_write(midi_hdl, hdr->lpData, hdr->dwBufferLength);
    midi_status = 0;
    hdr->dwFlags |= MHDR_DONE;
    midi_out_notify(notify, MOM_DONE, (UINT_PTR)hdr);
    return MMSYSERR_NOERROR;
}

static UINT midi_out_prepare(MIDIHDR *hdr, UINT hdr_size)
{
    if(hdr_size < offsetof(MIDIHDR, dwOffset) || !hdr || !hdr->lpData)
        return MMSYSERR_INVALPARAM;
    if(hdr->dwFlags & MHDR_PREPARED)
        return MMSYSERR_NOERROR;

    hdr->lpNext = 0;
    hdr->dwFlags |= MHDR_PREPARED;
    hdr->dwFlags &= ~(MHDR_DONE | MHDR_INQUEUE);
    return MMSYSERR_NOERROR;
}

static UINT midi_out_unprepare(MIDIHDR *hdr, UINT hdr_size)
{
    if(hdr_size < offsetof(MIDIHDR, dwOffset) || !hdr || !hdr->lpData)
        return MMSYSERR_INVALPARAM;
    if(hdr->dwFlags & MHDR_INQUEUE)
        return MIDIERR_STILLPLAYING;

    hdr->dwFlags &= ~MHDR_PREPARED;
    return MMSYSERR_NOERROR;
}

static UINT midi_out_get_devcaps(MIDIOUTCAPSW *caps, UINT size)
{
    static const WCHAR name[] = {'s','n','d','i','o',' ','M','I','D','I',0};
    MIDIOUTCAPSW c = {0};

    if(!caps)
        return MMSYSERR_INVALPARAM;

    c.wMid = 0xff;
    c.wPid = 1;
    c.vDriverVersion = 0x100;
    memcpy(c.szPname, name, sizeof(name));
    c.wTechnology = MOD_MIDIPORT;
    c.wChannelMask = 0xffff;
    memcpy(caps, &c, min(size, sizeof(c)));
    return MMSYSERR_NOERROR;
}

static UINT midi_out_reset(void)
{
    BYTE msg[6];
    unsigned int chn;

    if(!midi_hdl)
        return MIDIERR_NODEVICE;

    /* all notes off, reset controllers */
    for(chn = 0; chn < 16; chn++){
        msg[0] = msg[3] = 0xb0 | chn;
        msg[1] = 0x7b;
        msg[4] = 0x79;
        msg[2] = msg[5] = 0;
        mio_write(midi_hdl, msg, sizeof(msg));
    }
    midi_status = 0;
    return MMSYSERR_NOERROR;
}

static NTSTATUS sndio_midi_out_message(void *args)
{
    struct midi_out_message_params *params = args;
    UINT err;

    params->notify->send_notify = FALSE;

    if(params->dev_id){
        *params->err = MMSYSERR_BADDEVICEID;
        return STATUS_SUCCESS;
    }

    pthread_mutex_lock(&midi_lock);

    switch(params->msg){
    case DRVM_INIT:
    case DRVM_EXIT:
    case DRVM_ENABLE:
    case DRVM_DISABLE:
    case MODM_SETVOLUME:
        err = MMSYSERR_NOERROR;
        break;
    case MODM_GETNUMDEVS:
        err = 1;
        break;
    case MODM_GETDEVCAPS:
        err = midi_out_get_devcaps((MIDIOUTCAPSW *)params->param_1, params->param_2);
        break;
    case MODM_OPEN:
        err = midi_out_open((MIDIOPENDESC *)params->param_1, params->param_2, params->notify);
        break;
    case MODM_CLOSE:
        err = midi_out_close(params->notify);
        break;
    case MODM_DATA:
        err = midi_out_data(params->param_1);
        break;
    case MODM_LONGDATA:
        err = midi_out_long_data((MIDIHDR *)params->param_1, params->notify);
        break;
    case MODM_PREPARE:
        err = midi_out_prepare((MIDIHDR *)params->param_1, params->param_2);
        break;
    case MODM_UNPREPARE:
        err = midi_out_unprepare((MIDIHDR *)params->param_1, params->param_2);
        break;
    case MODM_RESET:
        err = midi_out_reset();
        break;
    default:
        err = MMSYSERR_NOTSUPPORTED;
    }

    pthread_mutex_unlock(&midi_lock);

    *params->err = err;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_midi_in_message(void *args)
{
    struct midi_in_message_params *params = args;

    params->notify->send_notify = FALSE;
    *params->err = params->msg == MIDM_GETNUMDEVS ? 0 : MMSYSERR_NOTSUPPORTED;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_midi_notify_wait(void *args)
{
    struct midi_notify_wait_params *params = args;

    *params->quit = TRUE;
    return STATUS_SUCCESS;
}

const unixlib_entry_t __wine_unix_call_funcs[] =
{
    sndio_not_implemented,
    sndio_not_implemented,
    sndio_not_implemented,
    sndio_not_implemented,
    sndio_get_endpoint_ids,
    sndio_create_stream,
    sndio_release_stream,
    sndio_start,
    sndio_stop,
    sndio_reset,
    sndio_get_render_buffer,
    sndio_release_render_buffer,
    sndio_get_capture_buffer,
    sndio_release_capture_buffer,
    sndio_is_format_supported,
    sndio_not_implemented,
    sndio_get_mix_format,
    sndio_get_device_period,
    sndio_get_buffer_size,
    sndio_get_latency,
    sndio_get_current_padding,
    sndio_get_next_packet_size,
    sndio_get_frequency,
    sndio_get_position,
    sndio_set_volumes,
    sndio_set_event_handle,
    sndio_not_implemented,
    sndio_test_connect,
    sndio_is_started,
    sndio_get_prop_value,
    sndio_not_implemented,
    sndio_midi_init,
    sndio_not_implemented,
    sndio_midi_out_message,
    sndio_midi_in_message,
    sndio_midi_notify_wait,
    sndio_not_implemented,
};

C_ASSERT(ARRAYSIZE(__wine_unix_call_funcs) == funcs_count);

#ifdef _WIN64

typedef UINT PTR32;

static NTSTATUS sndio_wow64_process_attach(void *args)
{
    SYSTEM_BASIC_INFORMATION info;

    NtQuerySystemInformation(SystemEmulationBasicInformation, &info, sizeof(info), NULL);
    zero_bits = (ULONG_PTR)info.HighestUserAddress | 0x7fffffff;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_test_connect(void *args)
{
    struct
    {
        PTR32 name;
        enum driver_priority priority;
    } *params32 = args;
    struct test_connect_params params =
    {
        .name = ULongToPtr(params32->name),
    };
    sndio_test_connect(&params);
    params32->priority = params.priority;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_get_endpoint_ids(void *args)
{
    struct
    {
        EDataFlow flow;
        PTR32 endpoints;
        unsigned int size;
        HRESULT result;
        unsigned int num;
        unsigned int default_idx;
    } *params32 = args;
    struct get_endpoint_ids_params params =
    {
        .flow = params32->flow,
        .endpoints = ULongToPtr(params32->endpoints),
        .size = params32->size
    };
    sndio_get_endpoint_ids(&params);
    params32->size = params.size;
    params32->result = params.result;
    params32->num = params.num;
    params32->default_idx = params.default_idx;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_create_stream(void *args)
{
    struct
    {
        PTR32 name;
        PTR32 device;
        EDataFlow flow;
        AUDCLNT_SHAREMODE share;
        UINT flags;
        REFERENCE_TIME duration;
        REFERENCE_TIME period;
        PTR32 fmt;
        HRESULT result;
        PTR32 channel_count;
        PTR32 stream;
    } *params32 = args;
    struct create_stream_params params =
    {
        .name = ULongToPtr(params32->name),
        .device = ULongToPtr(params32->device),
        .flow = params32->flow,
        .share = params32->share,
        .flags = params32->flags,
        .duration = params32->duration,
        .period = params32->period,
        .fmt = ULongToPtr(params32->fmt),
        .channel_count = ULongToPtr(params32->channel_count),
        .stream = ULongToPtr(params32->stream)
    };
    sndio_create_stream(&params);
    params32->result = params.result;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_release_stream(void *args)
{
    struct
    {
        stream_handle stream;
        HRESULT result;
    } *params32 = args;
    struct release_stream_params params =
    {
        .stream = params32->stream,
    };
    sndio_release_stream(&params);
    params32->result = params.result;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_get_render_buffer(void *args)
{
    struct
    {
        stream_handle stream;
        UINT32 frames;
        HRESULT result;
        PTR32 data;
    } *params32 = args;
    BYTE *data = NULL;
    struct get_render_buffer_params params =
    {
        .stream = params32->stream,
        .frames = params32->frames,
        .data = &data
    };
    sndio_get_render_buffer(&params);
    params32->result = params.result;
    *(unsigned int *)ULongToPtr(params32->data) = PtrToUlong(data);
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_get_capture_buffer(void *args)
{
    struct
    {
        stream_handle stream;
        HRESULT result;
        PTR32 data;
        PTR32 frames;
        PTR32 flags;
        PTR32 devpos;
        PTR32 qpcpos;
    } *params32 = args;
    BYTE *data = NULL;
    struct get_capture_buffer_params params =
    {
        .stream = params32->stream,
        .data = &data,
        .frames = ULongToPtr(params32->frames),
        .flags = ULongToPtr(params32->flags),
        .devpos = ULongToPtr(params32->devpos),
        .qpcpos = ULongToPtr(params32->qpcpos)
    };
    sndio_get_capture_buffer(&params);
    params32->result = params.result;
    *(unsigned int *)ULongToPtr(params32->data) = PtrToUlong(data);
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_is_format_supported(void *args)
{
    struct
    {
        PTR32 device;
        EDataFlow flow;
        AUDCLNT_SHAREMODE share;
        PTR32 fmt_in;
        HRESULT result;
    } *params32 = args;
    struct is_format_supported_params params =
    {
        .device = ULongToPtr(params32->device),
        .flow = params32->flow,
        .share = params32->share,
        .fmt_in = ULongToPtr(params32->fmt_in),
    };
    sndio_is_format_supported(&params);
    params32->result = params.result;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_get_mix_format(void *args)
{
    struct
    {
        PTR32 device;
        EDataFlow flow;
        PTR32 fmt;
        HRESULT result;
    } *params32 = args;
    struct get_mix_format_params params =
    {
        .device = ULongToPtr(params32->device),
        .flow = params32->flow,
        .fmt = ULongToPtr(params32->fmt)
    };
    sndio_get_mix_format(&params);
    params32->result = params.result;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_get_device_period(void *args)
{
    struct
    {
        PTR32 device;
        EDataFlow flow;
        HRESULT result;
        PTR32 def_period;
        PTR32 min_period;
    } *params32 = args;
    struct get_device_period_params params =
    {
        .device = ULongToPtr(params32->device),
        .flow = params32->flow,
        .def_period = ULongToPtr(params32->def_period),
        .min_period = ULongToPtr(params32->min_period),
    };
    sndio_get_device_period(&params);
    params32->result = params.result;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_get_buffer_size(void *args)
{
    struct
    {
        stream_handle stream;
        HRESULT result;
        PTR32 frames;
    } *params32 = args;
    struct get_buffer_size_params params =
    {
        .stream = params32->stream,
        .frames = ULongToPtr(params32->frames)
    };
    sndio_get_buffer_size(&params);
    params32->result = params.result;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_get_latency(void *args)
{
    struct
    {
        stream_handle stream;
        HRESULT result;
        PTR32 latency;
    } *params32 = args;
    struct get_latency_params params =
    {
        .stream = params32->stream,
        .latency = ULongToPtr(params32->latency)
    };
    sndio_get_latency(&params);
    params32->result = params.result;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_get_current_padding(void *args)
{
    struct
    {
        stream_handle stream;
        HRESULT result;
        PTR32 padding;
    } *params32 = args;
    struct get_current_padding_params params =
    {
        .stream = params32->stream,
        .padding = ULongToPtr(params32->padding)
    };
    sndio_get_current_padding(&params);
    params32->result = params.result;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_get_next_packet_size(void *args)
{
    struct
    {
        stream_handle stream;
        HRESULT result;
        PTR32 frames;
    } *params32 = args;
    struct get_next_packet_size_params params =
    {
        .stream = params32->stream,
        .frames = ULongToPtr(params32->frames)
    };
    sndio_get_next_packet_size(&params);
    params32->result = params.result;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_get_frequency(void *args)
{
    struct
    {
        stream_handle stream;
        HRESULT result;
        PTR32 freq;
    } *params32 = args;
    struct get_frequency_params params =
    {
        .stream = params32->stream,
        .freq = ULongToPtr(params32->freq)
    };
    sndio_get_frequency(&params);
    params32->result = params.result;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_get_position(void *args)
{
    struct
    {
        stream_handle stream;
        BOOL device;
        HRESULT result;
        PTR32 pos;
        PTR32 qpctime;
    } *params32 = args;
    struct get_position_params params =
    {
        .stream = params32->stream,
        .device = params32->device,
        .pos = ULongToPtr(params32->pos),
        .qpctime = ULongToPtr(params32->qpctime)
    };
    sndio_get_position(&params);
    params32->result = params.result;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_set_volumes(void *args)
{
    struct
    {
        stream_handle stream;
        float master_volume;
        PTR32 volumes;
        PTR32 session_volumes;
    } *params32 = args;
    struct set_volumes_params params =
    {
        .stream = params32->stream,
        .master_volume = params32->master_volume,
        .volumes = ULongToPtr(params32->volumes),
        .session_volumes = ULongToPtr(params32->session_volumes),
    };
    return sndio_set_volumes(&params);
}

static NTSTATUS sndio_wow64_set_event_handle(void *args)
{
    struct
    {
        stream_handle stream;
        PTR32 event;
        HRESULT result;
    } *params32 = args;
    struct set_event_handle_params params =
    {
        .stream = params32->stream,
        .event = ULongToHandle(params32->event)
    };

    sndio_set_event_handle(&params);
    params32->result = params.result;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_get_prop_value(void *args)
{
    struct propvariant32
    {
        WORD vt;
        WORD pad1, pad2, pad3;
        union
        {
            ULONG ulVal;
            PTR32 ptr;
            ULARGE_INTEGER uhVal;
        };
    } *value32;
    struct
    {
        PTR32 device;
        EDataFlow flow;
        PTR32 guid;
        PTR32 prop;
        HRESULT result;
        PTR32 value;
        PTR32 buffer; /* caller allocated buffer to hold value's strings */
        PTR32 buffer_size;
    } *params32 = args;
    PROPVARIANT value;
    struct get_prop_value_params params =
    {
        .device = ULongToPtr(params32->device),
        .flow = params32->flow,
        .guid = ULongToPtr(params32->guid),
        .prop = ULongToPtr(params32->prop),
        .value = &value,
        .buffer = ULongToPtr(params32->buffer),
        .buffer_size = ULongToPtr(params32->buffer_size)
    };
    sndio_get_prop_value(&params);
    params32->result = params.result;
    if (SUCCEEDED(params.result))
    {
        value32 = UlongToPtr(params32->value);
        value32->vt = value.vt;
        switch (value.vt)
        {
        case VT_UI4:
            value32->ulVal = value.ulVal;
            break;
        case VT_LPWSTR:
            value32->ptr = params32->buffer;
            break;
        default:
            FIXME("Unhandled vt %04x\n", value.vt);
        }
    }
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_midi_init(void *args)
{
    struct
    {
        PTR32 err;
    } *params32 = args;
    struct midi_init_params params =
    {
        .err = ULongToPtr(params32->err)
    };
    return sndio_midi_init(&params);
}

static NTSTATUS sndio_wow64_midi_message(void *args, UINT numdevs)
{
    struct
    {
        UINT dev_id;
        UINT msg;
        UINT user;
        UINT param_1;
        UINT param_2;
        PTR32 err;
        PTR32 notify;
    } *params32 = args;
    BOOL *send_notify = ULongToPtr(params32->notify);
    UINT *err = ULongToPtr(params32->err);

    *send_notify = FALSE;
    *err = params32->msg == numdevs ? 0 : MMSYSERR_NOTSUPPORTED;
    return STATUS_SUCCESS;
}

static NTSTATUS sndio_wow64_midi_out_message(void *args)
{
    return sndio_wow64_midi_message(args, MODM_GETNUMDEVS);
}

static NTSTATUS sndio_wow64_midi_in_message(void *args)
{
    return sndio_wow64_midi_message(args, MIDM_GETNUMDEVS);
}

static NTSTATUS sndio_wow64_midi_notify_wait(void *args)
{
    struct
    {
        PTR32 quit;
        PTR32 notify;
    } *params32 = args;
    BOOL *quit = ULongToPtr(params32->quit);

    *quit = TRUE;
    return STATUS_SUCCESS;
}

const unixlib_entry_t __wine_unix_call_wow64_funcs[] =
{
    sndio_wow64_process_attach,
    sndio_not_implemented,
    sndio_not_implemented,
    sndio_not_implemented,
    sndio_wow64_get_endpoint_ids,
    sndio_wow64_create_stream,
    sndio_wow64_release_stream,
    sndio_start,
    sndio_stop,
    sndio_reset,
    sndio_wow64_get_render_buffer,
    sndio_release_render_buffer,
    sndio_wow64_get_capture_buffer,
    sndio_release_capture_buffer,
    sndio_wow64_is_format_supported,
    sndio_not_implemented,
    sndio_wow64_get_mix_format,
    sndio_wow64_get_device_period,
    sndio_wow64_get_buffer_size,
    sndio_wow64_get_latency,
    sndio_wow64_get_current_padding,
    sndio_wow64_get_next_packet_size,
    sndio_wow64_get_frequency,
    sndio_wow64_get_position,
    sndio_wow64_set_volumes,
    sndio_wow64_set_event_handle,
    sndio_not_implemented,
    sndio_wow64_test_connect,
    sndio_is_started,
    sndio_wow64_get_prop_value,
    sndio_not_implemented,
    sndio_wow64_midi_init,
    sndio_not_implemented,
    sndio_wow64_midi_out_message,
    sndio_wow64_midi_in_message,
    sndio_wow64_midi_notify_wait,
    sndio_not_implemented,
};

C_ASSERT(ARRAYSIZE(__wine_unix_call_wow64_funcs) == funcs_count);

#endif /* _WIN64 */
