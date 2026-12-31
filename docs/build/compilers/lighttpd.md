<!-- Generated from scripts/generate_compiler_guides.py; do not edit directly. -->

# Manual source build: lighttpd

**Language:** English | [Deutsch](lighttpd.de.md)

## 1. Purpose and selected integration path

This guide describes the standalone build and runtime installation of `patched-native` on lighttpd. Sections 4–10 use native compiler/build tools, the connector source and a separately provided libmodsecurity; they need no Framework checkout or internal component builder. Compile before starting or reloading the proxy, then load its module or select the rebuilt binary. The optional repository test path is in Section 12.

## 2. Build components

libmodsecurity v3, lighttpd 1.4.85 source, the repository Entity-Body patch, a patched host, a matching connector module, a local runtime configuration, and loopback HTTP/1.1 traffic.

## Connector in this repository

- [lighttpd connector](../../../connectors/lighttpd/README.md)
- [Connector module source](../../../connectors/lighttpd/module/mod_msconnector.c)
- [Productive lighttpd sources](../../../connectors/lighttpd/src/)
- [Patched-host builder](../../../connectors/lighttpd/build/build_patched_host.sh)
- [Connector module builder](../../../connectors/lighttpd/build/build_module.sh)
- [Entity-Body patch](../../../connectors/lighttpd/patches/0001-lighttpd-msconnector-stream-hooks.patch)
- [Source mapping](../../../connectors/lighttpd/SOURCE_MAP.json)
- [Native lighttpd configuration](../../../connectors/lighttpd/config/lighttpd-native.conf)

This is the primary connector path for this guide: connectors/lighttpd/. The official host documentation in the following section explains only how to provide or build the host; it does not replace the connector source.

Section 7 builds the repository module against the matching patched host; official lighttpd documentation only provides the host source and host instructions.

## 3. Official upstream documentation

- **Source and scope:** [lighttpd INSTALL](https://github.com/lighttpd/lighttpd1.4/blob/master/INSTALL)
  Official prerequisites, Autotools/source-build, test, installation, and startup guidance. Version scope: Re-check INSTALL for the selected lighttpd release.
- **Source and scope:** [lighttpd Source Downloads](https://download.lighttpd.net/lighttpd/)
  Official release archives and checksum material. Version scope: The latest upstream release can differ from the repository patch pin.
- **Source and scope:** [lighttpd Documentation](https://redmine.lighttpd.net/projects/lighttpd/wiki)
  Official configuration and command documentation when applicable to the selected host release. Version scope: Check accessibility and release relevance before relying on a page.



## 4. Prerequisites

Build libmodsecurity first with the shared guide. Then install the selected host's documented development tools and keep the host, connector, headers, and libraries compatible.

```sh
command -v git cc c++ make
export CONNECTOR_ROOT="$(git rev-parse --show-toplevel)"
test -f "$CONNECTOR_ROOT/Makefile"
```


## 5. Prepare libmodsecurity v3

Build libmodsecurity v3 first with the shared guide:

[Build libmodsecurity v3](libmodsecurity.md)

The following hand-off uses the official simple-build default `/usr/local/modsecurity`. Override MODSECURITY_PREFIX, MODSECURITY_INCLUDE_DIR, or MODSECURITY_LIB_DIR only for a deliberately selected installation. It checks the header and chooses `lib64` only when `lib` lacks libmodsecurity.

```sh
export MODSECURITY_PREFIX="${MODSECURITY_PREFIX:-/usr/local/modsecurity}"
export MODSECURITY_INCLUDE_DIR="${MODSECURITY_INCLUDE_DIR:-$MODSECURITY_PREFIX/include}"
export MODSECURITY_LIB_DIR="${MODSECURITY_LIB_DIR:-$MODSECURITY_PREFIX/lib}"
if [ ! -f "$MODSECURITY_LIB_DIR/libmodsecurity.so" ] && [ -f "$MODSECURITY_PREFIX/lib64/libmodsecurity.so" ]; then
    MODSECURITY_LIB_DIR="$MODSECURITY_PREFIX/lib64"
fi
test -f "$MODSECURITY_INCLUDE_DIR/modsecurity/modsecurity.h"
test -f "$MODSECURITY_LIB_DIR/libmodsecurity.so"
```

## 6. Provide the host or proxy

### Simple path

The selected path requires a patched lighttpd source host. The first steps download the exact version required by the repository patch; the patch and host build follow under the source-build heading. Use a fresh external workspace for a new patch run so a reviewed patched copy is never silently nested or reused.

```sh
WORKDIR="$HOME/connector-build/lighttpd"
VERSION="1.4.85"
INSTALL_DIR="$HOME/.local/lighttpd-modsecurity"
```

#### Download lighttpd

This leaves the verified upstream source untouched so that the patch is applied only to a disposable copy.

```sh
mkdir -p "$WORKDIR"
cd "$WORKDIR"
curl -fLO "https://download.lighttpd.net/lighttpd/releases-1.4.x/lighttpd-1.4.85.tar.xz"
curl -fL "https://download.lighttpd.net/lighttpd/releases-1.4.x/lighttpd-$VERSION.sha256sum" -o "lighttpd-$VERSION.sha256sum"
awk -v archive="lighttpd-$VERSION.tar.xz" '$2 == archive { print }' "lighttpd-$VERSION.sha256sum" | sha256sum -c -
printf "%s  %s\n" "18de51b393bac4a6827879e1a7ff377c169e414bae92cd245091d80fc2601d13" "lighttpd-$VERSION.tar.xz" | sha256sum -c -
tar -xJf "lighttpd-$VERSION.tar.xz"
```

### What was installed or built?

The private prefix contains the patched lighttpd host. It does not contain the repository connector module yet.

### Source build and integrity checks

#### Create a working copy and test the patch

The first patch command only tests whether the selected source accepts the patch. The second command changes the disposable working copy.

```sh
cd "$WORKDIR"
export LIGHTTPD_PATCHED_SRC="$WORKDIR/lighttpd-$VERSION-patched"
test ! -e "$LIGHTTPD_PATCHED_SRC"
cp -a "lighttpd-$VERSION" "$LIGHTTPD_PATCHED_SRC"
cd "$LIGHTTPD_PATCHED_SRC"
patch --dry-run -p1 < "$CONNECTOR_ROOT/connectors/lighttpd/patches/0001-lighttpd-msconnector-stream-hooks.patch"
patch -p1 < "$CONNECTOR_ROOT/connectors/lighttpd/patches/0001-lighttpd-msconnector-stream-hooks.patch"
```

#### Build the patched host

This builds only the patched lighttpd host. The connector module is deliberately deferred to Section 7. The repository's `build_patched_core.sh` makes the same decision automatically after applying its patch to a disposable external source copy: it reuses an executable `configure`, otherwise it runs `autogen.sh` only in that patched source tree and requires an executable result. The pinned verified 1.4.85 release can lack generated `configure`. `autogen.sh` remains the upstream authority for its exact Autotools commands; the builder neither installs a package nor adds a network step. On failure it prints the bounded `autogen.log` output and reports the bootstrap phase and exit status, so a missing tool is named by the command that needs it. The validated environment had `autoconf`, `automake`, and `libtool` available, but that does not turn them into an unconditionally assumed list. A non-executable `autogen.sh` is used only when it declares `#!/bin/sh` or `#!/usr/bin/env sh`; no mode is changed.

```sh
if [ -x ./configure ]; then
    :
elif [ -x ./autogen.sh ]; then
    ./autogen.sh
elif [ -f ./autogen.sh ]; then
    case "$(sed -n '1p' ./autogen.sh)" in
        '#!/bin/sh'|'#!/usr/bin/env sh') sh ./autogen.sh ;;
        *) printf '%s\n' 'lighttpd bootstrap requires an executable configure or a usable POSIX autogen.sh' >&2; exit 77 ;;
    esac
else
    printf '%s\n' 'lighttpd bootstrap requires an executable configure or autogen.sh' >&2
    exit 77
fi
test -x ./configure
./configure --prefix="$INSTALL_DIR"
make -j2
make install
```

#### Optional: use an out-of-tree host build

Keep this advanced alternative for comparison or reproducible build layouts; it still builds only the patched host and uses the same explicit configure/bootstrap gate.

```sh
cd "$WORKDIR/lighttpd-$VERSION-patched"
if [ -x ./configure ]; then
    :
elif [ -x ./autogen.sh ]; then
    ./autogen.sh
elif [ -f ./autogen.sh ]; then
    case "$(sed -n '1p' ./autogen.sh)" in
        '#!/bin/sh'|'#!/usr/bin/env sh') sh ./autogen.sh ;;
        *) printf '%s\n' 'lighttpd bootstrap requires an executable configure or a usable POSIX autogen.sh' >&2; exit 77 ;;
    esac
else
    printf '%s\n' 'lighttpd bootstrap requires an executable configure or autogen.sh' >&2
    exit 77
fi
test -x ./configure
export LIGHTTPD_BUILD_DIR="$WORKDIR/build-$VERSION"
mkdir -p "$LIGHTTPD_BUILD_DIR"
cd "$LIGHTTPD_BUILD_DIR"
"$WORKDIR/lighttpd-$VERSION-patched/configure" --prefix="$INSTALL_DIR"
make -j2
make check
make install
```

### Check the result

The upstream 1.4.85 installation layout places lighttpd below sbin for this prefix.

```sh
"$INSTALL_DIR/sbin/lighttpd" -V
```

## 7. Build and integrate the connector

Compile the module against the patched source and generated config.h from Section 6. A stock package host does not supply these body hooks. The direct compiler and linker commands below need no Framework or internal builder. If the host was built out of tree, keep LIGHTTPD_BUILD_DIR pointing to that build; otherwise use the patched source directory. The private module directory is supplied explicitly to lighttpd with -m in Sections 8–10.

```sh
export HOST_BUILD_BASE="$HOME/connector-build/lighttpd"
export LIGHTTPD_PATCHED_SRC="$HOST_BUILD_BASE/lighttpd-1.4.85-patched"
export LIGHTTPD_BUILD_DIR="${LIGHTTPD_BUILD_DIR:-$LIGHTTPD_PATCHED_SRC}"
export LIGHTTPD_PREFIX="$HOME/.local/lighttpd-modsecurity"
export BUILD_ROOT="$HOST_BUILD_BASE/repository-build"
mkdir -p "$BUILD_ROOT"
OBJ_DIR="$(mktemp -d "$BUILD_ROOT/module-objects.XXXXXX")"
export LIGHTTPD_MODULE_DIR="$BUILD_ROOT/modules"
mkdir -p "$LIGHTTPD_MODULE_DIR"
test -f "$LIGHTTPD_BUILD_DIR/config.h"
grep -F LIGHTTPD_MSCONNECTOR_STREAM_HOOK_ABI_VERSION "$LIGHTTPD_PATCHED_SRC/src/plugin.h"
CC="${CC:-cc}"
compile_common() {
    "$CC" -std=c17 -fPIC -Wall -Wextra -Werror \
        -I "$CONNECTOR_ROOT/common/include" -I "$CONNECTOR_ROOT/common/runtime" \
        -I "$MODSECURITY_INCLUDE_DIR" -c "$1" -o "$2"
}
for source in "$CONNECTOR_ROOT"/common/src/*.c; do
    compile_common "$source" "$OBJ_DIR/common_$(basename "$source" .c).o"
done
for source in "$CONNECTOR_ROOT"/common/runtime/msconnector_runtime*.c; do
    compile_common "$source" "$OBJ_DIR/runtime_$(basename "$source" .c).o"
done
compile_common "$CONNECTOR_ROOT/connectors/profile_registry.c" "$OBJ_DIR/profile_registry.o"
"$CC" -std=c17 -fPIC -Wall -Wextra -Werror -DHAVE_CONFIG_H \
    -DMSCONNECTOR_LIGHTTPD_HOST_API -I "$LIGHTTPD_BUILD_DIR" \
    -I "$LIGHTTPD_PATCHED_SRC/src" -I "$CONNECTOR_ROOT" \
    -I "$CONNECTOR_ROOT/common/include" -I "$CONNECTOR_ROOT/common/runtime" \
    -c "$CONNECTOR_ROOT/connectors/lighttpd/src/lighttpd_modsecurity_mapper.c" \
    -o "$OBJ_DIR/lighttpd_modsecurity_mapper.o"
"$CC" -std=c17 -fPIC -Wall -Wextra -Werror -DHAVE_CONFIG_H \
    -I "$LIGHTTPD_BUILD_DIR" -I "$LIGHTTPD_PATCHED_SRC/src" -I "$CONNECTOR_ROOT" \
    -I "$CONNECTOR_ROOT/common/include" -I "$CONNECTOR_ROOT/common/runtime" \
    -c "$CONNECTOR_ROOT/connectors/lighttpd/module/mod_msconnector.c" \
    -o "$OBJ_DIR/mod_msconnector.o"
export LIGHTTPD_MODULE="$LIGHTTPD_MODULE_DIR/mod_msconnector.so"
"$CC" -shared "$OBJ_DIR"/*.o -L "$MODSECURITY_LIB_DIR" \
    "-Wl,-rpath,$MODSECURITY_LIB_DIR" -lmodsecurity -o "$LIGHTTPD_MODULE"
test -f "$LIGHTTPD_MODULE"
```

Unresolved lighttpd host symbols in this shared module are expected; the matching patched binary provides them when loading it. libmodsecurity itself must resolve. Deploy the patched executable, its matching host modules and mod_msconnector.so together; copying this module into an unrelated lighttpd installation does not establish ABI compatibility.

## 8. Configuration

The local rule below is a test rule, not a CRS rule. Keep configuration and runtime files outside the Git checkout.

```sh
export RULES_FILE="$HOST_BUILD_BASE/modsecurity-local.conf"
export LIGHTTPD_RUNTIME_CONFIG="$HOST_BUILD_BASE/msconnector-runtime.conf"
export LIGHTTPD_CONFIG="$HOST_BUILD_BASE/lighttpd-local.conf"
export LIGHTTPD_DOCUMENT_ROOT="$HOST_BUILD_BASE/htdocs"
mkdir -p "$LIGHTTPD_DOCUMENT_ROOT"
printf "lighttpd modsecurity test\n" > "$LIGHTTPD_DOCUMENT_ROOT/index.html"
cat > "$RULES_FILE" <<EOF
SecRuleEngine On
SecRule REQUEST_URI "@streq /blocked" "id:100001,phase:1,deny,status:403,log"
EOF
cat > "$LIGHTTPD_RUNTIME_CONFIG" <<EOF
enabled=on
rules_file=$RULES_FILE
request_body_mode=none
response_body_mode=none
phase4_mode=safe
EOF
cat > "$LIGHTTPD_CONFIG" <<EOF
server.compat-module-load = "disable"
server.modules = ( "mod_indexfile", "mod_msconnector", "mod_staticfile" )
index-file.names = ( "index.html" )
server.bind = "127.0.0.1"
server.port = 8080
server.document-root = "$LIGHTTPD_DOCUMENT_ROOT"
server.pid-file = "$HOST_BUILD_BASE/lighttpd.pid"
server.errorlog = "$HOST_BUILD_BASE/lighttpd-error.log"
msconnector.enabled = "enable"
msconnector.config-file = "$LIGHTTPD_RUNTIME_CONFIG"
EOF
```

## 9. Build and ABI validation

Validate the selected host, connector artifact, dynamic library resolution, and generated configuration before sending traffic.

The compiler needs headers, the linker needs the library, and the proxy's runtime loader must also find libmodsecurity and its dependencies. The HAProxy/lighttpd commands embed the selected library path; the NGINX configure adapter supplies its library link settings. Apache's local examples set LD_LIBRARY_PATH for the selected process. An export in your build shell does not configure a system service. For deployment, use your chosen trusted loader configuration or an explicit service environment and repeat the config check in that environment. Keep the SDK prefix available, and do not install duplicate library copies merely to hide a missing dependency.

```sh
"$LIGHTTPD_PREFIX/sbin/lighttpd" -tt -f "$LIGHTTPD_CONFIG" -m "$LIGHTTPD_MODULE_DIR"
"$LIGHTTPD_PREFIX/sbin/lighttpd" -V
file "$LIGHTTPD_MODULE"
ldd "$LIGHTTPD_MODULE" | grep -F libmodsecurity | grep -Fv "not found"
nm -D "$LIGHTTPD_MODULE" | grep -E "mod_msconnector_plugin_init$"
nm "$LIGHTTPD_PREFIX/sbin/lighttpd" | grep -E "mod_(indexfile|staticfile)_plugin_init$"
grep -F LIGHTTPD_MSCONNECTOR_STREAM_HOOK_ABI_VERSION "$LIGHTTPD_PATCHED_SRC/src/plugin.h"
```

## 10. Local HTTP/1.1 functional test

Run only against loopback. A 200 response on `/` and a 403 response on `/blocked` demonstrate the local rule path; they do not establish a broader claim.

```sh
LD_LIBRARY_PATH="$MODSECURITY_LIB_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" "$LIGHTTPD_PREFIX/sbin/lighttpd" -D -f "$LIGHTTPD_CONFIG" -m "$LIGHTTPD_MODULE_DIR" &
lighttpd_pid=$!
attempt=0
while [ "$attempt" -lt 50 ]; do
    if ! kill -0 "$lighttpd_pid" 2>/dev/null; then
        exit 1
    fi
    if [ "$(curl -sS --connect-timeout 1 -o /dev/null -w "%{http_code}" http://127.0.0.1:8080/ 2>/dev/null)" = "200" ]; then
        break
    fi
    attempt=$((attempt + 1))
    sleep 0.1
done
test "$attempt" -lt 50
test "$(curl -sS -o /dev/null -w "%{http_code}" http://127.0.0.1:8080/)" = "200"
test "$(curl -sS -o /dev/null -w "%{http_code}" http://127.0.0.1:8080/blocked)" = "403"
kill "$lighttpd_pid"
```

## 11. Package-assisted path

Status: `selected profile not available package-only`. Package queries deliberately precede installation. Use only the line matching the distribution.

Treat the host package, its matching development/API package, and connector build dependencies as separate inputs. The queries below establish local availability before a package name is selected; the final command prints the candidate host version. The connector component described above remains a source build whenever the selected module, service, middleware, or host patch is not part of that package.

```sh
apt-cache search lighttpd
dnf search lighttpd
lighttpd -V 2>/dev/null || true
```

A package can supply a comparison host and prerequisites, but it cannot supply this repository's versioned Entity-Body patch or a module built with matching patched headers. It is not a package-only version of the selected path.

## 12. Repository-controlled test path

This section follows the manual build. The targets automate and test the build and integration steps described above; they do not replace their technical documentation. Exit `77` means a deliberately blocked prerequisite, and one successful target is not a broader release claim.

```sh
export VERIFIED_RUN_PARENT="$HOME/modsecurity-connector-work"
mkdir -p "$VERIFIED_RUN_PARENT"
cd "$VERIFIED_RUN_PARENT"
git clone --recurse-submodules https://github.com/Easton97-Jens/ModSecurity-native-c-cpp.git
cd ModSecurity-native-c-cpp
git switch master
git submodule update --init --recursive
make check-framework
make prepare-runtime-components
make build-lighttpd
make check-config-lighttpd
make start-smoke-lighttpd
make runtime-smoke-lighttpd
run_id="lighttpd-core-$(date -u +%Y%m%dT%H%M%SZ)"
NO_CRS_RUN_ID="$run_id" make full-lifecycle-lighttpd-patched
NO_CRS_RUN_ID="$run_id" make evidence-check-lighttpd
```

## 13. Update and rebuild

Before an update, recheck the linked upstream documentation, release version, and configure/build options. Then repeat every affected host, connector, ABI, and local HTTP test.

```sh
git -C "$CONNECTOR_ROOT" pull --ff-only
# Rebuild the selected host and connector with the commands above.
```

## 14. Uninstall and cleanup

Do not copy files indiscriminately to `/usr/lib` and do not remove global directories. A user prefix does not need `sudo`. Remove evidence or logs only after deliberate review.

```sh
test ! -e "$HOME/connector-build/lighttpd" || find "$HOME/connector-build/lighttpd" -maxdepth 2 -mindepth 1 -print
test ! -e "$HOME/.local/lighttpd-modsecurity" || find "$HOME/.local/lighttpd-modsecurity" -maxdepth 2 -mindepth 1 -print
test ! -e "$HOME/modsecurity-connector-work" || find "$HOME/modsecurity-connector-work" -maxdepth 2 -mindepth 1 -print
# Review the listed external paths first; remove only a chosen host-build or test directory.
```

## 15. Troubleshooting

Common: for missing headers or libraries, return to the shared guide's advanced section and check the deliberately selected prefix and pkg-config output. For an ABI failure, rebuild host, headers, and connector from the same selected source set.

If patch dry-run fails, do not force it: verify the exact 1.4.85 source and patch checksum. If the module cannot load, rebuild the patched core and module from the same source/header/configuration set.

## 16. Variables and placeholders

| Variable/placeholder | Meaning |
| --- | --- |
| CONNECTOR_ROOT | Git top level of this checkout; connector scripts are called from it. |
| RULES_FILE | Local test-rule file, not a CRS rule file. |
| MODSECURITY_PREFIX | libmodsecurity installation prefix. The official simple-build default is /usr/local/modsecurity. |
| MODSECURITY_INCLUDE_DIR | libmodsecurity header directory selected from MODSECURITY_PREFIX. |
| MODSECURITY_LIB_DIR | libmodsecurity shared-library directory selected from MODSECURITY_PREFIX; the hand-off detects lib64 when needed. |
| VERIFIED_RUN_PARENT | External parent for a fresh repository-test checkout and its test artifacts. |
| run_id | Unique identifier for one repository-controlled full-lifecycle run. |
| NO_CRS_RUN_ID | Exported full-lifecycle identifier for the following Make invocation; it keeps evidence and runtime data separated. |
| HOST_BUILD_BASE | Connector-specific external directory for sources, builds, configuration, and local logs. |
| BUILD_ROOT | External build and runtime root for repository-owned connector components. |
| LD_LIBRARY_PATH | Process-local loader search path used only for a documented local module or service check; do not set it globally. |
| lighttpd_pid | Local started-lighttpd process ID from $!; use it only in the same shell run. |
| OBJ_DIR | Fresh external directory for PIC module objects. |
| CC | C compiler executable; cc unless deliberately overridden. |
| source | Current C source in the explicit copy/compile loop. |
| LIGHTTPD_PATCHED_SRC | Disposable patched copy of the selected source. |
| LIGHTTPD_BUILD_DIR | Out-of-tree patched lighttpd build directory. |
| LIGHTTPD_PREFIX | Private patched host installation prefix. |
| LIGHTTPD_SOURCE_DIR | Patched lighttpd source tree supplied to the connector module builder. |
| LIGHTTPD_BUILD_ROOT | Matching patched lighttpd build tree that provides generated headers and config.h. |
| LIGHTTPD_CONNECTOR_OUT_DIR | External intermediate output directory for the connector module build. |
| LIGHTTPD_MSCONNECTOR_CORE_MODE | Builder mode that requires the patched lighttpd core ABI. |
| LIGHTTPD_MODULE_DIR | External directory for the matching connector module. |
| LIGHTTPD_MODULE | Built matching module path. |
| LIGHTTPD_RUNTIME_CONFIG | Connector runtime rules/mode configuration. |
| LIGHTTPD_DOCUMENT_ROOT | External document root containing the explicit loopback test page. |
| LIGHTTPD_CONFIG | Local lighttpd server configuration. |
| WORKDIR | External lighttpd source workspace. |
| VERSION | Exact lighttpd version required by the repository patch. |
| INSTALL_DIR | Private patched lighttpd installation prefix. |

## 17. Boundaries and non-claims

These instructions describe a reproducible development and integration build. They are not a production release. They do not claim complete CRS coverage, a complete protocol or platform matrix, or package-path equivalence when a host patch, module, middleware, or service is absent.
