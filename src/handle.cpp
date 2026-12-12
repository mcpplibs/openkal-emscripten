// The operations every handle has (openkal 0.27): its release and its stream, dispatched on its kind
// to the unit of the interface the kind belongs to. A wasm module starts no program, so it holds no
// pipe and receives no stream: an owned stream is released as a descriptor.
#include "sys.h"
#include "internal.h"

#include <unistd.h>

extern "C" {

void kal_close(kal_handle h) {
    switch (h.kind) {
        case KAL_KIND_DIR:          oke_fs_close_dir(kal_dir{ h.h }); return;
        case KAL_KIND_FILE:         oke_fs_close_file(kal_file{ h.h }); return;
        case KAL_KIND_CONN:         oke_net_close(kal_conn{ h.h }); return;
        case KAL_KIND_LISTENER:     oke_net_close_listener(kal_listener{ h.h }); return;
        case KAL_KIND_DATAGRAM:     oke_datagram_close(kal_datagram{ h.h }); return;
        case KAL_KIND_STREAM_OWNED: if (h.h > 2 && h.h < 65536) ::close(static_cast<int>(h.h)); return;
        default: return;   // a borrowed stream, or a kind this platform does not have
    }
}

kal_stream kal_stream_of(kal_handle h) {
    switch (h.kind) {
        case KAL_KIND_FILE:         return oke_fs_stream(kal_file{ h.h });
        case KAL_KIND_CONN:         return oke_net_stream(kal_conn{ h.h });
        case KAL_KIND_STREAM:
        case KAL_KIND_STREAM_OWNED: return kal_stream{ h.h };
        default:                    return kal_stream{ ~kal_uintptr{0} };   // every operation on it is invalid
    }
}

}  // extern "C"
