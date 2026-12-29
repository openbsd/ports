#! /usr/bin/perl

# ex:ts=8 sw=4:
# $OpenBSD: Quirks.pm,v 1.1881 2026/12/29 18:22:35 sthen Exp $
#
# Copyright (c) 2009 Marc Espie <espie@openbsd.org>
#
# Permission to use, copy, modify, and distribute this software for any
# purpose with or without fee is hereby granted, provided that the above
# copyright notice and this permission notice appear in all copies.
#
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
# WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
# MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
# ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
# WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
# ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
# OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

use strict;
use warnings;
use OpenBSD::PackageName;

package OpenBSD::Quirks;

sub new
{
	my ($class, $version) = @_;
	if ($version <= 5) {
		return OpenBSD::Quirks5->new;
	} else {
		return undef;
	}
}

package OpenBSD::Quirks5;
use Config;
sub new
{
	my $class = shift;

	bless {}, $class;
}


# ->tweak_list(\@l, $state):
#	allows Quirks to do anything to the list of packages to install,
#	if something is needed. Usually, it won't do anything
sub tweak_list
{
}

# packages to remove
# stem => existing file   hash table
#	if file exists, then it's now in base and we can remove it.

my $p5a = $Config{archlib};
my $p5 = "/usr/libdata/perl5";
my $base_exceptions = {
# 7.7
	'p5-Test2-Suite' => '/usr/libdata/perl5/Test2/Suite.pm',
	'p5-Term-Table' => '/usr/libdata/perl5/Term/Table.pm',
	'pkgconf' => '/usr/bin/pkg-config',
# 8.1
	'got' => '/usr/bin/got',
	'gotd' => '/usr/sbin/gotd',
	'gotsysd' => '/usr/sbin/gotsysd',
	'gotwebd' => '/usr/sbin/gotwebd',
	'gitwrapper' => '/usr/bin/gitwrapper',
};

my $stem_extensions = {
# 7.2
	'tracker-miners' => 'tracker3-miners',
	'tracker' => 'tracker3',
	'libgweather' => 'libgweather4',
	'spidermonkey78' => 'spidermonkey91',
	'gmime' => 'gmime30',
	'fcitx-pinyin' => 'fcitx-chinese-addons',
	'py-quixote' => 'py3-quixote',
	'py-requests' => 'py3-requests',
	'py-chardet' => 'py3-chardet',
	'chrome-gnome-shell' => 'gnome-browser-connector',
	'tdesktop-qt6' => 'tdesktop',
	'blocksruntime' => 'libdispatch',
	'py-mongo' => 'py3-mongo',
	'py-wheel' => 'py3-wheel',
	'py-idna' => 'py3-idna',
	'py-urllib3' => 'py3-urllib3',
	'py-packaging' => 'py3-packaging',
	'py-certifi' => 'py3-certifi',
	'py-ecdsa' => 'py3-ecdsa',
	'py-virtualenv' => 'py3-virtualenv',
	'webkitgtk4' => 'webkitgtk41',
	'py-llvmlite' => 'py3-llvmlite',
	'py-dpkt' => 'py3-dpkt',
	'py-dbus' => 'py3-dbus',
	'dspy' => 'd-spy',
	'i3-mousedrag' => 'i3',
# 7.3
	'spidermonkey91' => 'spidermonkey102',
	'dleyna-core' => 'dleyna',
	'gnome-todo' => 'endeavour',
	'go-ipfs' => 'kubo',
	'py-zc-lockfilezc.lockfile' => 'py3-zc-lockfile',
	'py3-zc-lockfilezc.lockfile' => 'py3-zc-lockfile',
	'py-elfesteem' => 'py3-miasm', # merged
	'py-miasm' => 'py3-miasm',
	'py-cssselect' => 'py3-cssselect',
	'py-cparser' => 'py3-cparser',
	'py-authres' => 'py3-authres',
	'py-policyd-spf' => 'py3-policyd-spf',
	'py-spf' => 'py3-spf',
	'py-nose' => 'py3-nose',
	'py-xdg' => 'py3-xdg',
	'i3-gaps' => 'i3',
	'rebar' => 'rebar3',
	'gortr' => 'stayrtr',
	'py-wxPython' => 'py3-wxPython',
	'py-modulegraph' => 'py3-modulegraph',
	'py-psutil' => 'py3-psutil',
	'py-lxml' => 'py3-lxml',
	'py-pyglet' => 'py3-pyglet',
	'py-suds' => 'py3-suds',
	'py-serial' => 'py3-serial',
	'py3-wxPython-webkit' => 'py3-wxPython-webview',
	'wxWidgets-webkit' => 'wxWidgets-webview',
	'ring' => 'rust-ring',
# 7.4
	'aarch64-none-elf-gcc-linaro' => 'aarch64-none-elf-gcc',
	'arm-none-eabi-gcc-linaro' => 'arm-none-eabi-gcc',
	'py3-sabyenc' => 'py3-sabctools',
	'py-libdnet' => 'py3-libdnet',
	'scons-py2' => 'scons',
	'qxlsx' => 'qt5-qxlsx',
	'py-altgraph' => 'py3-altgraph',
	'pymodbus' => 'py3-pymodbus',
	'py-yaml' => 'py3-yaml',
	'kalendar' => 'merkuro',
# 7.5
	'py-reportlab' => 'py3-reportlab',
	'py-simplejson' => 'py3-simplejson',
	'oce' => 'opencascade',
	'spidermonkey102' => 'spidermonkey115',
	'endeavor' => 'endeavour',
	'py-cryptodome' => 'py3-cryptodome',
	'py-yara' => 'py3-yara',
	'py-pefile' => 'py3-pefile',
	'py-plugnplay' => 'py3-plugnplay',
	'py-tabulate' => 'py3-tabulate',
	'py-funcy' => 'py3-funcy',
	'py-intervaltree' => 'py3-intervaltree',
	'py-sortedcontainers' => 'py3-sortedcontainers',
	'py-future' => 'py3-future',
	'py-capstone' => 'py3-capstone',
	'iosevka-fixed-slab' => 'iosevka-slab',
	'py-six' => 'py3-six',
	'py-binaryornot' => 'py3-binaryornot',
	'py-cython' => 'py3-cython',
	'py-analyzemft' => 'py3-analyzemft',
	'llama' => 'walk',
	'py-setuptools-git' => 'py3-setuptools-git',
	'unison' => 'unison-gui',
	'sendxmpp' => 'go-sendxmpp',
	'libreddit' => 'redlib',
	'rebar3' => 'erl25-rebar3',
# 7.6
	'stalwart-cli' => 'stalwart-mail',
	'stalwart-jmap' => 'stalwart-mail',
	'stalwart-imap' => 'stalwart-mail',
	'stalwart-smtp' => 'stalwart-mail',
	'BlockZone' => 'blockzone',
	'tepl' => 'libgedit-tepl',
	'py3-pep517' => 'py3-pyproject_hooks',
	'web-eid-native-chrome' => 'web-eid-chrome',
	'kuserfeedback' => 'kf6-kuserfeedback',
	'kgamma5' => 'kgamma',
	'baloo-widgets-kf5' => 'kf6-baloo-widgets',
	'dolphin-kf5' => 'kf6-dolphin',
	'ffmpegthumbs-kf5' => 'kf6-ffmpegthumbs',
	'svgpart-kf5' => 'kf6-svgpart',
	'kdegraphics-thumbnailers-kf5' => 'kf6-kdegraphics-thumbnailers',
	'libkdegames-kf5' => 'kf6-libkdegames',
	'systemsettings-kf5' => 'kf6-systemsettings',
	'libkscreen-kf5' => 'kf6-libkscreen',
	'kdeplasma-addons-kf5' => 'kf6-kdeplasma-addons',
	'kaccounts-integration' => 'kf6-kaccounts-integration',
	'apertium-en-es' => 'apertium-eng-spa',
	'monitoring-plugins-samba' => 'monitoring-plugins',
	'extra-cmake-modules' => 'kf6-extra-cmake-modules',
	'breeze-icons' => 'kf6-breeze-icons',
	'py3-buildbot-react-console-view' => 'py3-buildbot-console-view',
	'py3-buildbot-react-waterfall-view' => 'py3-buildbot-waterfall-view',
	'py3-buildbot-react-waterfall-view' => 'py3-buildbot-waterfall-view',
	'py3-buildbot-www-react' => 'py3-buildbot-www',
# 7.7
	'libkomparediff2-kf5' => 'kf6-libkomparediff2',
	'tracker3' => 'tinysparql',
	'tracker3' => 'localsearch',
	'spidermonkey115' => 'spidermonkey128',
	'blas' => 'lapack',
	'cblas' => 'lapack',
	'kio-extras' => 'kf6-kio-extras',
	'py-rcsparse' => 'py3-rcsparse',
	'py3-jsonschema-spec' => 'py3-jsonschema-path',
	'kdepim-runtime-kf5' => 'kdepim-runtime',
	'kcron-kf5' => 'kcron',
	'dolphin-plugins-kf5' => 'dolphin-plugins',
	'audiocd-kio-kf5' => 'audiocd-kio',
	'py3-path.py' => 'py3-path',
	'gstreamer1-plugins-bad' => 'gst-plugins-bad',
	'gstreamer1-plugins-base' => 'gst-plugins-base',
	'gstreamer1-plugins-good' => 'gst-plugins-good',
	'gstreamer1-plugins-libav' => 'gst-libav',
	'gstreamer1-plugins-ugly' => 'gst-plugins-ugly',
	'libksane-kf5' => 'libksane',
	'marble-kf5' => 'marble',
	'ksanecore' => 'kf6-ksanecore',
	'libkcompactdisc-kf5' => 'kf6-libkcompactdisc',
	'c-icap-clamav' => 'c-icap-modules',
	'c-icap-urlcheck' => 'c-icap-modules',
# 7.8
	'coq' => 'rocq',
	'totem' => 'showtime',
	'py-numpy' => 'py3-numpy',
	'py-Pillow' => 'py3-Pillow',
	'py-opengl' => 'py3-opengl',
	'compton-conf' => 'picom-config',
	'minetest' => 'luanti',
	'qcoro-qt6' => 'qcoro',
	'libaccounts-qt6' => 'libaccounts-qt',
	'kdsoap-qt6' => 'kdsoap-qt',
	'spyder3' => 'spyder',
	'p5-URI-ws' => 'p5-URI',
	'llama-cpp' => 'llama.cpp',
# 7.9
	'spidermonkey128' => 'spidermonkey140',
	'evince' => 'papers',
	'devhelp' => 'manuals',
	'ipython3' => 'ipython',
	'js128' => 'js140',
	'g95' => 'gfortran',
	'py-dns' => 'py3-dns',
	'py-game' => 'py3-game',
	'gpgme-qt' => 'qgpgme',
	'GSL' => 'microsoft-gsl',
	'kdegraphics-mobipocket-kf5' => 'kf6-kdegraphics-mobipocket',
	'kdiagram-qt6' => 'kdiagram',
	'wycheproof-testvectors' => 'wycheproof',
	'ruby34-openfact' => 'openfact',
	'ruby34-hiera3' => 'hiera3',
	'ruby34-hiera-eyaml' => 'hiera-eyaml',
	'ruby34-hiera-eyaml-gpg' => 'hiera-eyaml-gpg',
	'ruby34-hiera-file' => 'hiera-file',
	'ruby34-puppet-lint' => 'puppet-lint',
	'ruby34-r10k' => 'r10k',
	'adobe-source-sans-pro' => 'adobe-source-sans',
	'adobe-source-serif-pro' => 'adobe-source-serif',
	'puppet' => 'openvox',
	'puppetserver' => 'openvox-server',
	'ruby34-puppetserver-ca' => 'openvoxserver-ca',
	'puppetdb' => 'openvoxdb',
	'puppetdb-termini' => 'openvoxdb-termini',
	'ruby34-facter' => 'openfact',
	'godot-sharp' => 'godot3-sharp',
	'godot4' => 'godot44',
	'godot-tools' => 'godot-editor',
	'godot4-editor' => 'godot-editor',
	'webkitgtk40' => 'webkitgtk41',
# 8.0
	'kcalendarcore' => 'kf6-kcalendarcore',
	'libkcddb-kf5' => 'kf6-libkcddb',
	'vegastrike-data' => 'vegastrike-utcs',
	'vegastrike-extra' => 'vegastrike-utcs',
	'vegastrike-music' => 'vegastrike-utcs',
	'vegastrike-speech' => 'vegastrike-utcs',
	'erl26-rebar3' => 'erl28-rebar3',
	'kmime' => 'kf6-kmime',
	'p7zip' => '7zip',
	'p7zip-rar' => '7zip-rar',
# 8.1
	'kyua-cli' => 'kyua',
	'kyua-testers' => 'kyua',
	'terraform' => 'opentofu',
	'libkexiv2-kf5' => 'kf6-libkexiv2',
	'pinentry-qt5' => 'pinentry-qt',
	'pinentry-qt6' => 'pinentry-qt',
	'nginx-headers-more' => 'nginx-headers_more',
	'pgpool-II' => 'pgpool',
};

my $obsolete_reason = {};
my $obsolete_regexp = [];
sub setup_obsolete_reason
{
	while (@_ >= 2) {
		my ($i, $stem) = (shift, shift);
		if (ref $stem eq 'Regexp') {
			push (@$obsolete_regexp, [$stem, $i]);
		} else {
			$obsolete_reason->{$stem} = $i;
		}
	}
}

# this list is put in the "wrong" order (index => stem) because we
# want to put regexps as well in there (see the terraform or hs entries
# for instance)
setup_obsolete_reason(
# 7.2
	3 => qr{^ruby27-},
	3 => 'gnome-documents',
	3 => 'lumail',
	3 => 'kalarmcal',
	5 => 'gnats',
	3 => 'gnome-books',
	6 => 'go-bootstrap',
	13 => 'py-typing',
	6 => 'py-funcsigs',
	6 => 'py-statistics',
	13 => 'pyrex',
	3 => 'luasoldout',
	3 => 'honeyd',
	47 => 'totd',
	6 => 'py3-importlib_resources',
	3 => 'py3-uv',
	6 => 'py3-blist',
	6 => 'mlt',
	6 => 'mlt-gpl',
	6 => 'webvfx',
	6 => 'libXp',
	5 => 'gamin',
	6 => 'py-futures',
	0 => 'p5-Crypt-Serpent',
	5 => 'compiz-bcop',
	5 => 'ccsm',
	5 => 'compizconfig-python',
	5 => 'compiz',
	5 => 'libcompizconfig',
	5 => 'compiz-plugins-main',
	5 => 'usrsctp',
	0 => 'shapezio',
	3 => 'boar',
# 7.3
	3 => 'evolution-rss',
	3 => 'libgfbgraph',
	3 => 'gnome-online-miners',
	3 => 'libzapojit',
	3 => 'librest',
	3 => 'seahorse-sharing',
	14 => 'electron',
	5 => 'xalan-j',
	5 => 'opencdk',
	5 => 'klaxon',
	3 => 'sentinel',
	3 => 'sslScanner',
	5 => 'softhsm',
	1 => 'chntpw',
	5 => 'nbaudit',
	1 => 'despoof',
	51 => 'zebedee',
	3 => 'slurpie',
	1 => 'samdump2',
	1 => 'smbsniff',
	0 => 'fragroute',
	3 => 'ikeman',
	3 => 'libperseus',
	0 => 'hatchet',
	51 => 'ctunnel',
	3 => 'py-libpcap',
	3 => 'supybot',
	3 => 'dissy',
	1 => 'stm32loader',
	3 => 'tmda',
	3 => 'spambayes',
	13 => 'nmap-zenmap',
	0 => 'uucpd',
	6 => 'py-sqlite2',
	13 => 'py-ipaddr',
	3 => 'hlfl',
	6 => 'caribou',
	5 => 'riak',
	15 => 'rmilter',
	3 => 'gotweb',
	6 => 'go-net',
	6 => 'go-goptlib',
	0 => 'xco',
	6 => 'go-sys',
	6 => 'go-crypto',
	6 => 'go-ed25519',
	6 => 'go-siphash',
	6 => 'go-text',
	6 => 'cryptcat',
	6 => 'pilot-link',
	6 => 'jpilot',
	3 => 'midori',
	3 => 'pykaraoke',
	3 => 'sk1',
	0 => 'pgadmin3',
	3 => 'rapidsvn',
	0 => 'chbg',
	3 => 'wammu',
	3 => 'winwrangler',
	3 => 'gtkhotkey',
	3 => 'libwnck',
	6 => 'ap-utils',
	6 => 'kibana',
	6 => 'elasticsearch',
	3 => 'ogmrip',
	3 => 'shrip',
# 7.4
	3 => qr{^ruby30-},
	3 => 'compton',
	16 => 'depotdownloader',
	3 => 'residualvm',
	5 => 'p5-Test-Group',
	4 => 'thedarkmod',
	3 => 'qtav',
	3 => 'ruby31-mysql',
	3 => 'ruby32-mysql',
	3 => 'libquicktime',
	3 => 'gnome-twitch',
	5 => 'sfio',
	3 => 'parrot',
	3 => 'kfloppy',
	3 => 'py3-hypatia',
	1 => 'reprepro',
	5 => 'ocaml-pcre',
	1 => 'breeze-grub',
	3 => 'mldonkey',
	3 => 'monotone',
	3 => 'botan',
	3 => 'bg5ps',
	1 => 'libxcvt',
	1 => 'ocaml-camlp4',
	1 => 'ocaml-camlp5',
	3 => 'freetype',
	3 => 'freetype-doc',
	6 => 'ipcheck',
# 7.5
	3 => 'psi',
	3 => 'coccinella',
	13 => 'py-snack',
	5 => 'wxglade',
	57 => 'barony',
	3 => 'exa',
	6 => 'libgnomekbd',
	3 => 'xmlrpc-c',
	1 => 'pwntools',
	1 => 'floss',
	5 => 'py-enum34',
	5 => 'py-viv_utils',
	5 => 'py-vivisect',
	3 => 'irc',
	1 => 'volatility',
	3 => 'driconf',
	3 => 'GAMMApage',
	3 => 'comix',
	3 => 'hwsensorsbeat',
	3 => 'jailkit',
	13 => 'p5-sybperl',
	3 => 'xprobe2',
	3 => 'minbif',
	3 => 'atlas',
	3 => 'dicepassc',
	5 => 'py-parsing',
	3 => 'freehdl',
	3 => 'freetalk',
	2 => 'trojita',
	5 => 'birdfont',
	5 => 'libxmlbird',
	5 => 'py-m2r',
	64 => 'qsyncthingtray',
	3 => 'h2o',
	3 => 'smtube',
	3 => 'goldendict',
	13 => 'mkplaylist',
	1 => 'proteus',
	1 => qr{^tryton},
# 7.6
	3 => qr{^ruby31-},
	5 => 'py3-pyls-black',
	5 => 'py3-python-language-server',
	5 => 'py3-python-jsonrpc-server',
	3 => 'dvdrip',
	3 => 'subtitleripper',
	3 => 'transcode',
	3 => 'phonon-backend-gstreamer',
	0 => 'gone',
	3 => 'opensmtpd-extras',
	3 => 'opensmtpd-extras-mysql',
	3 => 'opensmtpd-extras-pgsql',
	3 => 'opensmtpd-extras-redis',
	13 => 'opensmtpd-extras-python',
	3 => 'pdf2djvu',
	3 => 'py3-fsb5',
	3 => 'khotkeys',
	3 => 'ksysguard',
	3 => 'php-weathermap',
	3 => 'boris',
	3 => 'pg_statsinfo',
	3 => 'pg_stats_reporter',
	3 => 'lightly',
	5 => 'sofia-sip',
	3 => 'pgfouine',
	6 => 'py3-backports-strenum',
	3 => 'vpnc',
	3 => 'seahorse-nautilus',
	3 => 'libcryptui',
	3 => 'gnome-screenshot',
	3 => 'libgnome-keyring',
	1 => 'fnaify',
	3 => 'adsuck',
	6 => 'p5-Net-ICQ2000',
	6 => 'vicq',
	3 => 'iaxclient',
	3 => 'iaxclient-tcl',
	3 => 'kguitar',
	6 => 'mftrace',
# 7.7
	3 => 'pavuk',
	13 => 'potamus',
	3 => 'fleet',
	3 => 'xml-security-c',
	3 => 'utox',
	3 => 'vino',
	3 => 'kipi-plugins',
	3 => 'knotes',
	3 => 'libkipi',
	3 => 'icli',
	3 => 'cheese',
	3 => 'libcheese',
	3 => 'telegram-purple',
	6 => 'gnome-initial-setup',
	3 => 'pcmanfm',
	3 => 'libfm',
	3 => qr{^nextcloud-(27|28|29)},
	3 => 'cvs20hg',
	3 => 'git-cvs',
	7 => 'py3-uncompyle6',
	6 => 'py-arsenic',
	3 => 'py3-setuptools_scm_git_archive',
	0 => 'burpsuite',
	7 => 'govc',
	7 => 'vcsim',
	5 => 'sqlite',
	3 => 'swish-e',
	3 => 'p5-SWISH-API',
	3 => 'akonadi-notes',
	3 => 'quictls',
	6 => 'py3-setuptools-git',
	11 => 'rpki-data',
	5 => 'pycha',
	10 => 'gotosocial',
	5 => 'xsd',
	3 => 'kross-interpreters-kf5',
	3 => 'py3-notmuch',
	3 => 'pop3d',
	3 => 'myrddin',
	3 => 'ksql',
	6 => 'py-elasticsearch-curator',
	6 => 'py-ipython_genutils',
# 7.8
	3 => qr{^ruby32-},
	6 => 'gnome-video-effects',
	3 => 'gnome-dictionary',
	3 => 'gnome-photos',
	3 => 'tsung',
	3 => 'mysticmine',
	3 => 'fretsonfire',
	3 => 'py-lpsolve',
	12 => 'rcube-markasjunk2',
	12 => 'rcube-sieverules',
	3 => 'rcube-yubikey-plugin',
	3 => 'qjson',
	3 => 'mysql-utilities',
	5 => 'cdk',
	5 => 'libdazzle',
	5 => 'clutter-gst',
	3 => 'bruce',
	4 => 'icedtea-web',
	3 => 'ruby34-rgen',
	5 => 'libmusicbrainz',
	5 => 'libunique',
	3 => 'makefaq',
# 7.9
	3 => 'clamnailer',
	3 => 'clamav-unofficial-sigs',
	3 => 'forcedattack',
	3 => 'pathological',
	3 => 'pyganim',
	5 => 'pygame_sdl2',
	3 => 'dynagen',
	3 => 'termshark',
	11 => 'py3-lief',
	1 => 'rdp',
	71 => 'mininet',
	6 => 'dovecot-fts-xapian',
	3 => 'javahelp',
	3 => 'jd-gui',
	6 => 'minecraft',
	1 => 'stringtemplate',
	4 => 'deskzilla-lite',
	4 => 'processing',
	4 => 'thinkingrock',
	13 => 'tls-attacker',
	17 => 'onionshare',
	17 => 'onionshare-gui',
	48 => 'phpldapadmin',
	9 => 'pypy',
	1 => 'ruby33-capybara-webkit',
	1 => 'ruby34-capybara-webkit',
	1 => 'ruby40-capybara-webkit',
	2 => 'qtwebkit',
	3 => 'usmb',
	2 => 'libgdata',
	3 => 'py3-cookies',
	6 => 'nix',
	46 => 'exim',
	46 => 'exim-eximon',
	3 => 'kf6-libkcompactdisc',
# 8.0
	3 => qr{^ruby33-},
	5 => 'XawMu',
	3 => 'facette',
	5 => 'telepathy-logger',
	0 => 'xpilot',
	0 => 'xasteroids',
	0 => 'axe',
	3 => 'unit',
	3 => 'unit-perl',
	3 => 'unit-php81',
	3 => 'unit-php82',
	3 => 'unit-php83',
	3 => 'unit-php84',
	3 => 'unit-python',
	3 => 'unit-ruby',
	3 => 'xquote',
	5 => 'xbae',
	6 => 'trickle',
	3 => 'liboil',
	3 => 'modlogan',
	3 => 'xcopilot',
	3 => 'yould',
	9 => 'flang',
	9 => 'flang-driver',
	9 => 'libpgmath',
	3 => 'p5-Data-Entropy',
	3 => 'tmate',
	45 => 'ntopng',
	3 => 'awscli-plugin-endpoint',
	1 => 'gemini-cli',
	16 => 'secrets',
# 8.1
	0 => 'py3-axolotl',
	0 => 'py3-axolotl-curve25519',
	0 => 'py3-straight.plugin',
	3 => 'bupstash',
	6 => 'py3-py',
	7 => 'swival',
	7 => 'py3-litellm',
	7 => 'py3-mcp',
	0 => 'py3-wstools',
	6 => 'py3-test-runner',
	6 => 'py3-atomicerites',
	6 => 'py3-engineio',
	6 => 'py3-socketio',
	6 => 'py3-socketio-client',
	3 => 'libgda',
	8 => 'py3-ailment',
	8 => 'py3-angr',
	8 => 'py3-archinfo',
	8 => 'py3-claripy',
	8 => 'py3-cle',
	8 => 'py3-pyvex',
	8 => 'py3-z3-solver',
	8 => 'angr-vex',
	18 => 'bing',
	18 => 'icmpinfo',
	18 => 'sympa',
	6 => 'tpb',
	9 => 'anki',
	18 => 'gringotts',
	8 => 'milter-greylist',
	5 => 'libgringotts',
	18 => 'xps',
	3 => 'cervisia',
	6 => 'ipaudit',
	8 => 'nomad',
	3 => 'blockgame',
	3 => 'multimc',
	3 => 'prboom',
	3 => 'prboom-plus',
	3 => 'py3-sqlparse',
	6 => 'ctftools',
	3 => 'postgresql-pllua',
	3 => 'postgresql_autodoc',
	5 => 'kdelibs4support',
	8 => 'dma',
	8 => 'mailman',
	5 => 'py-dnspython',
	0 => 'p5-X-Osd',
	19 => 'libdigidocpp',
	19 => 'qdigidoc4',
);
# beware, if ports with an RDEP on Python 3 are removed in a release where
# the Python major version has changed (e.g. 3.13->3.14 between 7.9 and 8.0)
# they need to be listed as @conflict/pkgpath in lang/python/3 and not here,
# otherwise an update from a release with an old python version to one with
# a newer version will fail to merge updates. (this is not currently planned
# for 8.0->8.1)

# these should be pkgnames, there was some hope that pkg_add might later
# be able to act on these directly.
my $obsolete_suggestion = {
# 7.2
	'exa' => 'eza',
	'go-bootstrap' => 'go',
# 7.4
	'depotdownloader' => 'steamctl',
	'residualvm' => 'scummvm',
# 7.5
	'coccinella' => [qw(dino mcabber gajim pidgin)],
	'goldendict' => 'goldendict-ng',
	'psi' => [qw(dino mcabber gajim pidgin)],
# 7.6
	'opensmtpd-extras' => [qw(opensmtpd-table-ldap opensmtpd-table-passwd opensmtpd-table-socketmap opensmtpd-table-sqlite)],
	'opensmtpd-extras-mysql' => 'opensmtpd-table-mysql',
	'opensmtpd-extras-pgsql' => 'opensmtpd-table-postgresql',
	'opensmtpd-extras-redis' => 'opensmtpd-table-redis',
# 7.7
	'sqlite' => 'sqlite3',
# 7.9
	'dovecot-fts-xapian' => 'dovecot-fts-flatcurve',
	'jd-gui' => 'vineflower',
	'minecraft' => 'multimc',
	'tls-attacker' => 'py3-tlsfuzzer',
	'usmb' => 'susmb',
# 8.0
	'facette' => 'grafana',
# 8.1
	'multimc' => 'prismlauncher',
	'blockgame' => 'prismlauncher',
	'prboom' => 'dsda-doom',
	'prboom-plus' => 'dsda-doom',
};

# reasons for obsolete packages
my $obsolete_message = {
	0 => "ancient software that doesn't work",
	1 => "no benefit to being packaged",
	2 => "no longer maintained and full of security holes",
	3 => "no longer maintained upstream",
	4 => "unmaintained port that was blocking other changes in ports",
	5 => "outdated and/or no longer required by other ports",
	6 => "no longer useful",
	7 => "removed in favor of using the language's package manager",
	8 => "outdated port, needs someone interested enough to update it",
	9 => "not working correctly",
	10 => "other OS suggested, or see https://docs.gotosocial.org/en/latest/advanced/builds/nowasm/",
	11 => "no longer packageable",
	12 => "use the alternative plugin distributed with roundcube instead (markasjunk, managesieve)",
	13 => "has a dependency on obsolete software",
	14 => "horrible ecosystem",
	15 => "use rspamd's internal milter support instead",
	16 => "dependencies for recent versions can't be met",
	17 => "outdated port, security problems in the last ported version",
	18 => "outdated, broken and/or dangerous setuid-root port",
	19 => "outdated and unmaintained, newer versions are incompatible with LibreSSL (web-eid-native may still be useful)",
	45 => "doesn't handle OpenBSD's bpf_timeval properly",
	46 => "setuid-root software with a track record of security issues",
	47 => "DNS network daemon running as root and not using random source ports. use DNS64 support in unbound or isc-bind",
	48 => "1.x does not support current PHP, 2.x is tricky to package, see https://github.com/leenooks/phpLDAPadmin/wiki/Installation-Instructions#install-from-the-source-code",
	51 => "no longer maintained upstream, consider using socat or SSH",
	57 => "frequent breakage with new versions, required openal audio backend has been orphaned for > 1 year",
	64 => "no longer maintained upstream, crashes when showing the Syncthing web interface, use a browser",
	71 => "stale fork, requires Python 2, wants long gone switch(4), example does nothing (may destroy existing interfaces)",
};

# ->is_base_system($handle, $state):
#	checks whether an existing handle is now part of the base system
#	and thus no longer needed.

sub is_base_system
{
	my ($self, $handle, $state) = @_;

	my $pkgname = $handle->pkgname;
	my $stem = OpenBSD::PackageName::splitstem($pkgname);

	my $test = $base_exceptions->{$stem};
	if (defined $test) {
		require File::Glob;
		if (defined File::Glob::bsd_glob($test)) {
			$state->say("Removing #1 (part of base system now)", 
			    $pkgname);
			return 1;
		} else {
			$state->say("Not removing #1, #2 not found", 
			    $pkgname, $test);
			return 0;
		}
	} else {
		return 0;
	}
}

# ->filter_obsolete(\@list)
# explicitly mark packages as no longer there. Remove them from the
# list of "normal" stuff.

sub filter_obsolete
{
	my ($self, $list, $state) = @_;
	my @in = @$list;
	$list = [];
	for my $pkgname (@in) {
		my $stem = OpenBSD::PackageName::splitstem($pkgname);
		my $reason = $obsolete_reason->{$stem};
		if (!defined $reason) {
			for my $o (@$obsolete_regexp) {
				if ($pkgname =~ m/$o->[0]/) {
					$reason = $o->[1];
					last;
				}
			}
		}
		my $suggestion = $obsolete_suggestion->{$stem};
		my @l = ();
		if (defined $reason) {
			push(@l, $obsolete_message->{$reason});
		}
		if (defined $suggestion) {
			if (ref($suggestion)) {
				$suggestion = join(', ', @$suggestion);
			}
			push(@l, $state->f("suggest #1", $suggestion));
		}
		if (@l > 0) {
			$state->say("Obsolete package: #1 (#2)", $pkgname, 
			    join(', ', @l));
		} else {
			push(@$list, $pkgname);
		}
	}
}


# ->tweak_search(\@s, $handle, $state):
#	tweaks the normal search for a given handle, in case (for instance)
#	of a stem name change.

sub tweak_search
{
	my ($self, $l, $handle, $state) = @_;

	if (@$l == 0 || !$l->[0]->can("add_stem")) {
		return;
	}
	my $stem = OpenBSD::PackageName::splitstem($handle->pkgname);
	$self->may_add_stems($l->[0], $stem, $state);
}

# ->may_add_stems($object, $stem, $state):
# 	may add stems to an object using $object->add_stem
#	based on a given stem.

sub may_add_stems
{
	my ($self, $object, $stem, $state) = @_;

	# transparently update old debug names into new
	my $dbg = $stem;
	if ($dbg =~ s/^debug-(.*)/$1.dbg/) {
		$object->add_stem($dbg);
	}

	my $extra = $stem_extensions->{$stem};
	if (defined $extra) {
		if (ref $extra) {
			for my $e (@$extra) {
				$object->add_stem($e);
			}
		} else {
			$object->add_stem($extra);
		}
	}
}

# list of
#   cat/path => badspec
my $cve = {
	'archivers/brotli' => 'brotli-<1.0.9',
	'archivers/cabextract' => 'cabextract-<1.8',
	'archivers/libmspack' => 'libmspack-<0.8alpha',
	'archivers/lz4' => 'lz4-<1.9.3p0',
	'archivers/p5-Archive-Zip' => 'p5-Archive-Zip-<1.64',
	'audio/flac' => 'flac-<1.3.0p1',
	'databases/mariadb,-main' => 'mariadb-client-<10.3.22',
	'databases/mariadb,-server' => 'mariadb-server-<10.3.15',
	'databases/postgresql,-main' => 'postgresql-client-<10.6',
	'databases/postgresql,-server' => 'postgresql-server-<10.6',
	'databases/sqlite3' => 'sqlite3-<3.25.3',
	'devel/apache-ant' => 'apache-ant-<1.10.9',
	'devel/git,-main' => 'git-<2.35.2',
	'devel/git,-svn' => 'git-svn-<2.35.2',
	'devel/git,-x11' => 'git-x11-<2.35.2',
	'devel/jansson' => 'jansson-<2.14',
	'devel/jenkins/devel' => 'jenkins-<2.154',
	'devel/jenkins/stable' => 'jenkins-<2.138.4',
	'devel/libgit2/libgit2' => 'libgit2-<0.27.7',
	'devel/mercurial,-main' => 'mercurial-<4.5.3p1',
	'devel/mercurial,-x11' => 'mercurial-x11-<4.5.3p1',
	'devel/pcre' => 'pcre-<8.38',
	'devel/sdl2-image' => 'sdl2-image-<2.0.4',
	'editors/vim,-main' => 'vim-<8.1.1483',
	'games/gnuchess' => 'gnuchess-<6.2.9',
	'graphics/png' => 'png-<1.6.37',
	'graphics/tiff' => 'tiff-<4.0.4beta',
	'lang/php/7.1,-main' => 'php->7.1,<7.1.29',
	'lang/php/7.2,-main' => 'php->7.2,<7.2.18',
	'lang/php/7.3,-main' => 'php->7.3,<7.3.5',
	'lang/python/2.7,-main' => 'python->2.7,<2.7.16',
	'lang/python/3.7,-main' => 'python->3.7,<3.7.9',
	'lang/python/3.8,-main' => 'python->3.8,<3.8.8',
	'lang/python/3.9,-main' => 'python->3.9,<3.9.2',
	'lang/ruby/2.3,-main' => 'ruby-<2.3.8',
	'lang/ruby/2.4,-main' => 'ruby->2.4,<2.4.5p2',
	'lang/ruby/2.5,-main' => 'ruby->2.5,<2.5.5',
	'lang/ruby/2.6,-main' => 'ruby->2.6,<2.6.2',
	'mail/dovecot,-server' => 'dovecot-<2.3.10.1',
	'mail/exim,-main' => 'exim-<4.97', # ...at least
	'mail/isync' => 'isync-<1.4.4',
	'mail/mailman' => 'mailman-<2.1.30',
	'mail/p5-Mail-SpamAssassin' => 'p5-Mail-SpamAssassin-<3.4.4',
	'mail/roundcubemail' => 'roundcubemail-<1.3.8',
	'math/hdf5' => 'hdf5-<1.8.21',
	'multimedia/libquicktime' => 'libquicktime-<1.2.4p13',
	'net/curl' => 'curl-<7.65.0',
	'net/dhcpcd' => 'dhcpcd-<7.2.2',
	'net/dino' => 'dino-<0.2.1',
	'net/haproxy' => 'haproxy-<2.4.4',
	'net/icecast' => 'icecast-<2.4.4',
	'net/irssi' => 'irssi-<1.2.1',
	'net/isc-bind' => 'isc-bind-<9.16.3',
	'net/libssh' => 'libssh-<0.9.5',
	'net/libssh2' => 'libssh2-<1.8.2',
	'net/lldpd' => 'lldpd-<0.7.18p0',
	'net/miniupnp/miniupnpd' => 'miniupnpd-<2.3.0',
	'net/mosquitto' => 'mosquitto-<1.5.6',
	'net/ntp' => 'ntp-<4.2.8pl7',
	'net/openconnect' => 'openconnect-<8.10',
	'net/openvpn' => 'openvpn-<2.4.9',
	'net/powerdns,-main' => 'powerdns-<4.1.5',
	'net/powerdns,-mysql' => 'powerdns-mysql-<4.1.5',
	'net/powerdns,-pgsql' => 'powerdns-pgsql-<4.1.5',
	'net/powerdns_recursor' => 'powerdns-recursor-<4.3.1',
	'net/rsync' => 'rsync-<3.1.3p0',
	'net/samba,-main' => 'samba-<4.8.18',
	'net/tinc' => 'tinc-<1.0.35v0',
	'net/transmission,-gtk' => 'transmission-gtk-<2.84',
	'net/transmission,-main' => 'transmission-<2.84',
	'net/transmission,-qt' => 'transmission-qt-<2.84',
	'net/wget' => 'wget-<1.20.3',
	'net/wireshark,-gtk' => 'wireshark-gtk-<2.6.3',
	'net/wireshark,-main' => 'wireshark-<2.6.3',
	'net/wireshark,-text' => 'tshark-<2.6.3',
	'net/zeromq' => 'zeromq-<4.3.3',
	'net/znc' => 'znc-<1.7.3',
	'print/cups,-main' => 'cups-<1.7.4',
	'security/clamav' => 'clamav-<0.100.2',
	'security/libssh' => 'libssh-<0.9.4',
	'security/opensc' => 'opensc-<0.20.0',
	'security/openssl/1.1' => 'openssl-<1.1.1g',
	'security/polarssl' => 'mbedtls-<2.16.12',
	'security/sudo' => 'sudo-<1.8.31',
	'shells/bash' => 'bash-<4.3.27',
	'sysutils/ansible,-main' => 'ansible-<2.7.1',
	'sysutils/borgbackup/1.2' => 'borgbackup-<1.2.5',
	'sysutils/mcollective' => 'mcollective-<2.5.3',
	'sysutils/rclone' => 'rclone-<1.53.3',
	'sysutils/salt' => 'salt-<3002',
	'telephony/asterisk,-main' => 'asterisk-<13.23.1',
	'telephony/coturn' => 'turnserver-<4.5.1.2',
	'textproc/mdbook' => 'mdbook-<0.4.6',
	'www/apache-httpd,-main' => 'apache-httpd-<2.4.35',
	'www/bozohttpd' => 'bozohttpd-<20130711p0',
	'www/chromium' => 'chromium-<69.0.3497.100',
	'www/gitea' => 'gitea-<1.7.6',
	'www/hiawatha' => 'hiawatha-<10.8.4',
	'www/iridium' => 'iridium-<2018.5.67',
	'www/jupyter-notebook' => 'jupyter-notebook-<5.7.8',
	'www/jupyter-notebook,python3' => 'jupyter-notebook3-<5.7.8',
	'www/mozilla-firefox' => 'firefox-<62.0.2p0',
	'www/nginx' => 'nginx-<1.4.1',
	'www/p5-CGI-Application' => 'p5-CGI-Application-<4.50p0',
	'www/p5-Catalyst-Plugin-Static-Simple' => 'p5-Catalyst-Plugin-Static-Simple-<0.36',
	'www/privoxy' => 'privoxy-<3.0.31',
	'www/py-bottle' => 'py-bottle-<0.12.19',
	'www/py-bottle,python3' => 'py3-bottle-<0.12.19',
	'www/py-django/lts' => 'py-django-lts-<1.11.19',
	'www/py-django/stable' => 'py-django-<2.1.6',
	'www/py-requests' => 'py-requests-<2.20.0',
	'www/py-requests,python3' => 'py3-requests-<2.20.0',
	'www/py-urllib3' => 'py-urllib3-<1.26.5',
	'www/py-urllib3,python3' => 'py3-urllib3-<1.26.5',
	'www/ruby-rack,ruby24' => 'ruby24-rack-<2.0.6',
	'www/ruby-rack,ruby25' => 'ruby25-rack-<2.0.6',
	'www/tomcat/v7' => 'tomcat-<7.0.104',
	'www/tomcat/v8' => 'tomcat-<8.5.55',
	'www/tomcat/v9' => 'tomcat-<9.0.35',
	'www/webkitgtk4' => 'webkitgtk4-<2.20.5',
	'www/yt-dlp' => 'yt-dlp-<2023.11.16',
	'x11/gnome/gdm' => 'gdm-<3.28.3',
	'x11/rdesktop' => 'rdesktop-<1.8.4',
};
# please maintain sort order in above $cve list, future updates need to
# replace existing entries


# ->check_security($path)
#	return an insecure specification for the matching path
#	e.g., you should update.

sub check_security
{
	my ($self, $path) = @_;
	if (defined $cve->{$path}) {
		return $cve->{$path};
	} else {
		return undef;
	}
}

my $optional_tag = {
#	emacs => 'emacs-*|xemacs-*',
};

# -> is_optional_tag($tag)
#	return either undef or a pkgspec where to find the definition

sub is_optional_tag
{
	my ($self, $tag) = @_;
	return $optional_tag->{$tag->name};
}

# doesn't do anything yet, but will be used to check consistency eventually
sub sanity_check
{
	my $self = shift;
	my $rc = 0;
	my $pointed;
	while (my ($k, $v) = each %$obsolete_reason) {
		if (!defined $obsolete_message->{$v}) {
			print STDERR "$k points to $v with no message\n";
			$rc = 1;
		}
		$pointed->{$v} = 1;
	}
	# XXX until we merge regexps
	$pointed->{21} = 1;
	while (my ($k, $v) = each %$obsolete_message) {
		if (!$pointed->{$k}) {
			print STDERR "Message key $k ($v) is unused\n";
			$rc = 1;
		}
	}
	exit $rc if $rc;
}

1;
