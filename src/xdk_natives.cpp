// Functions of the XDK's libraries done by Any360's host code (any360/host/xdk_natives.h) instead of their
// recompiled code. Each binding keeps the function's own code as its fallback; --any360_xdk_natives=false runs the
// functions' own code alone.
#include "any360/host/xdk_natives.h"

// The D3D runtime's GPU wait step (eight db16cyc pauses, then the device's stop flag at 10941, the ring's read
// pointer through 10896, the hang check through sub_82819318 after 5000 ms): its callers in the runtime (the
// ring-space wait sub_82813C40 among them) loop on it while the GPU has not passed a ring position or written a
// fence. On the console the pauses give the hardware thread's time away; recompiled they are nothing and the loop
// spins a processor. With the graphics on Any360 it sleeps until the GPU moves on instead (any360_d3d_wait_sleep).
ANY360_XDK_BIND(827FF5D0, D3dGpuWaitStep)
