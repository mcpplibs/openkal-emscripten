// What one unit of this implementation defines for another: the operations each interface's unit
// implements for one kind of resource, which the general operations of openkal 0.27 --- kal_close,
// kal_stream_of, kal_props, and openkal.conn --- dispatch to. None begins with `kal_', so none is part
// of the surface (clause 9).
#pragma once
#include "sys.h"
#include <openkal.h>

extern "C" {

// fs.cpp
void oke_fs_close_dir(kal_dir d);
void oke_fs_close_file(kal_file f);
kal_stream oke_fs_stream(kal_file f);
// datagram.cpp
void oke_datagram_close(kal_datagram d);

// net.cpp: the stream shape, the only one this platform has
int oke_net_connect(const kal_endpoint* to, kal_conn* out);
int oke_net_listen(const kal_endpoint* local, kal_listener* out);
int oke_net_accept(kal_listener l, kal_conn* out);
int oke_net_listen_at(kal_dir base, const char* name, kal_uintptr len, kal_listener* out);
int oke_net_connect_at(kal_dir base, const char* name, kal_uintptr len, kal_conn* out);
kal_stream oke_net_stream(kal_conn c);
int oke_net_peer(kal_conn c, kal_endpoint* out);
int oke_net_local(kal_conn c, kal_endpoint* out);
int oke_net_listener_local(kal_listener l, kal_endpoint* out);
int oke_net_shutdown(kal_conn c, int direction);
void oke_net_close(kal_conn c);
void oke_net_close_listener(kal_listener l);

// Each interface's properties (kal_props).
kal_uintptr oke_random_props(void);
kal_uintptr oke_time_props(void);
kal_uintptr oke_task_props(void);   // threads/task.cpp, in a `-pthread' link only
kal_uintptr oke_datagram_props(void);
kal_uintptr oke_net_props(void);

}
