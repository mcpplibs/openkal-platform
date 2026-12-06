// What a program of this platform reads of the network (0.32.4). A name is
// resolved through the C library --- its resolver reads /etc/resolv.conf and
// /etc/hosts --- and the roots are read from the names a TLS library above it
// looks at. On Linux and macOS these are the system's own files; on Windows the
// directory openkal-windows 0.23.4 supplies as /etc, without which every name
// went to 127.0.0.1 and no root was found (mcpplibs/openkal#73).
#include <netdb.h>
#include <sys/socket.h>
#include <cstdio>
#include <cstring>
#include <initializer_list>

namespace {

int addresses(const char* host) {
    addrinfo hints{};
    hints.ai_socktype = SOCK_STREAM;
    addrinfo* found = nullptr;
    const int r = getaddrinfo(host, "443", &hints, &found);
    if (r != 0) {
        std::printf("names: %s not resolved (%s)\n", host, gai_strerror(r));
        return 0;
    }
    int n = 0;
    for (addrinfo* p = found; p; p = p->ai_next) ++n;
    freeaddrinfo(found);
    return n;
}

const char* roots() {
    static char head[65536];
    for (const char* bundle : { "/etc/ssl/certs/ca-certificates.crt", "/etc/pki/tls/certs/ca-bundle.crt",
                                "/etc/ssl/cert.pem" }) {
        std::FILE* f = std::fopen(bundle, "rb");
        if (!f) continue;
        const std::size_t n = std::fread(head, 1, sizeof head - 1, f);
        std::fclose(f);
        head[n] = 0;
        if (std::strstr(head, "-----BEGIN CERTIFICATE-----")) return bundle;
    }
    return nullptr;
}

}  // namespace

int main() {
    const int remote = addresses("github.com");
    const int local = addresses("localhost");
    const char* bundle = roots();
    if (!bundle) std::printf("names: no bundle of roots\n");
    if (remote == 0 || local == 0 || !bundle) return 1;
    std::printf("names ok: github.com %d, localhost %d, roots %s\n", remote, local, bundle);
    return 0;
}
