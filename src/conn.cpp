// openkal.conn (openkal 0.27, clause 7.22) on this platform: the stream shape alone.
//
// A wasm module's sockets are the embedding's (net.cpp): a stream to an address, where the embedding
// gives one. It starts no program and has no local socket that carries descriptors, so the message
// shapes and the stream with handles are not provided, and kal_props(KAL_IFACE_CONN) withholds them.
#include "sys.h"
#include "internal.h"

namespace {

bool known_shape(kal_uintptr shape) { return (shape & ~(KAL_CONN_MESSAGE | KAL_CONN_HANDLES)) == 0; }

// Exactly one of a name and an endpoint.
int place_kind(const kal_place* at) {
    if (at == nullptr || at->size < sizeof(kal_place)) return -1;
    const bool name = at->name != nullptr || at->len != 0;
    const bool address = at->endpoint != nullptr;
    if (name == address) return -1;
    return name ? 0 : 1;
}

}  // namespace

extern "C" {

int kal_conn_pair(kal_uintptr shape, kal_conn* a, kal_conn* b) {
    if (!known_shape(shape) || a == nullptr || b == nullptr) return kal_err_invalid;
    return kal_err_not_supported;
}

int kal_conn_listen(kal_uintptr shape, const kal_place* at, kal_listener* out) {
    if (!known_shape(shape) || out == nullptr) return kal_err_invalid;
    if (shape != 0) return kal_err_not_supported;
    switch (place_kind(at)) {
        case 0: return oke_net_listen_at(at->dir, at->name, at->len, out);
        case 1: return oke_net_listen(at->endpoint, out);
        default: return kal_err_invalid;
    }
}

int kal_conn_accept(kal_listener l, kal_conn* out) { return oke_net_accept(l, out); }

int kal_conn_open(kal_uintptr shape, const kal_place* at, kal_conn* out) {
    if (!known_shape(shape) || out == nullptr) return kal_err_invalid;
    if (shape != 0) return kal_err_not_supported;
    switch (place_kind(at)) {
        case 0: return oke_net_connect_at(at->dir, at->name, at->len, out);
        case 1: return oke_net_connect(at->endpoint, out);
        default: return kal_err_invalid;
    }
}

int kal_conn_adopt(kal_stream, kal_uintptr shape, kal_conn* out) {
    if (!known_shape(shape) || out == nullptr) return kal_err_invalid;
    return kal_err_not_supported;   // no program here is given one by a starter
}

int kal_conn_send(kal_conn c, const kal_message* m, kal_uintptr* sent) {
    if (m == nullptr || sent == nullptr || m->size < sizeof(kal_message)) return kal_err_invalid;
    if (m->count != 0) return kal_err_not_supported;
    const kal_intptr n = kal_stream_write(oke_net_stream(c), m->bytes, m->len);
    if (n < 0) { *sent = 0; return static_cast<int>(-n); }
    *sent = static_cast<kal_uintptr>(n);
    return kal_ok;
}

int kal_conn_recv(kal_conn c, kal_message* m) {
    if (m == nullptr || m->size < sizeof(kal_message)) return kal_err_invalid;
    const kal_intptr n = kal_stream_read(oke_net_stream(c), m->bytes, m->len);
    if (n < 0) return static_cast<int>(-n);
    m->len = static_cast<kal_uintptr>(n);
    m->count = 0;
    return kal_ok;
}

int kal_conn_shutdown(kal_conn c, int direction) { return oke_net_shutdown(c, direction); }

int kal_conn_endpoint(kal_handle h, int which, kal_endpoint* out) {
    if (out == nullptr) return kal_err_invalid;
    if (h.kind == KAL_KIND_CONN) {
        if (which == KAL_CONN_PEER) return oke_net_peer(kal_conn{ h.h }, out);
        if (which == KAL_CONN_LOCAL) return oke_net_local(kal_conn{ h.h }, out);
        return kal_err_invalid;
    }
    if (h.kind == KAL_KIND_LISTENER && which == KAL_CONN_LOCAL) return oke_net_listener_local(kal_listener{ h.h }, out);
    return kal_err_invalid;
}

int kal_conn_limits(kal_uintptr shape, kal_uintptr* bytes, kal_uintptr* handles) {
    if (!known_shape(shape) || bytes == nullptr || handles == nullptr) return kal_err_invalid;
    if (shape != 0) return kal_err_not_supported;
    *bytes = ~kal_uintptr{0};
    *handles = 0;
    return kal_ok;
}

}  // extern "C"
