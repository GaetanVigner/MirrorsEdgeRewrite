// Functions of the XDK's libraries done by Any360's host code (any360/host/xdk_natives.h, any360/host/d3d_draw.h)
// instead of their recompiled code. Each binding keeps the function's own code as its fallback;
// --any360_xdk_natives=false runs the functions' own code alone. The addresses are Mirror's Edge's builds of the
// functions (titles/mirrorsedge/modules.json in Any360: each sits in a library range).
#include <bit>
#include <cstring>

#include "any360/host/d3d_cases.h"
#include "any360/host/d3d_draw.h"
#include "any360/host/d3d_selftest.h"
#include "any360/host/xdk_natives.h"
#include "d3d_layout.h"

// The D3D device layout of this title's runtime (d3d_layout.h, made by the build from Any360's
// titles/mirrorsedge/d3d_layout.json: any360_d3d_layout in CMakeLists.txt), set before the title's first D3D call.
[[maybe_unused]] static const bool kD3dLayoutSet =
    (::any360::host::rexglue::xdk::SetD3dLayout(mirrorsedge_d3d::kLayout), true);

// The guest function at `address` runs Any360's D3D handler `handler` (any360::host::rexglue::d3d_draw), with its
// own code as the fallback.
#define MIRRORSEDGE_BIND_D3D(address, handler)                                                              \
  extern "C" void __imp__sub_##address(PPCContext& __restrict ctx, uint8_t* base);                         \
  extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base) {                               \
    ::any360::host::rexglue::d3d_draw::handler(ctx, base, &__imp__sub_##address);                          \
  }

// The D3D runtime's GPU wait step (eight db16cyc pauses, then the device's stop flag at 10941, the ring's read
// pointer through 10896, the hang check through sub_82819318 after 5000 ms): its callers in the runtime (the
// ring-space wait sub_82813C40 among them) loop on it while the GPU has not passed a ring position or written a
// fence. On the console the pauses give the hardware thread's time away; recompiled they are nothing and the loop
// spins a processor. With the graphics on Any360 it sleeps until the GPU moves on instead (any360_d3d_wait_sleep).
// r3: a structure whose first word is the device. The D3D self-test (any360_d3d_selftest, Any360's docs/D3D.md: the D3D
// functions bound below, both ways on generated inputs) starts from here.
extern "C" void __imp__sub_827FF5D0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_827FF5D0(PPCContext& __restrict ctx, uint8_t* base) {
  uint32_t device;
  std::memcpy(&device, base + ctx.r3.u32, 4);
  ::any360::host::rexglue::d3d::SawDevice(ctx, base, std::byteswap(device));
  ::any360::host::rexglue::xdk::D3dGpuWaitStep(ctx, base, &__imp__sub_827FF5D0);
}

// The C runtime.
ANY360_XDK_BIND(829E3C48, CrtCopyForward)
ANY360_XDK_BIND(829E55B0, CrtMemset)
ANY360_XDK_BIND(829E3F18, CrtWcscpy)
ANY360_XDK_BIND(829E3F38, CrtWcslen)
ANY360_XDK_BIND(829E5DD0, CrtWcscmp)
ANY360_XDK_BIND(829E8940, CrtWcsncpy)
ANY360_XDK_BIND(829E6738, CrtStrncpy)
ANY360_XDK_BIND(829E7000, CrtStrstr)
ANY360_XDK_BIND(829F40C0, CrtStrrchr)
ANY360_XDK_BIND(829E7E60, CrtStrncmp)
ANY360_XDK_BIND(829E9650, CrtStricmp)
ANY360_XDK_BIND(829F4F48, CrtMbtowc)
ANY360_XDK_BIND(829E8DD8, CrtIsnan)
ANY360_XDK_BIND(829EE070, CrtGetExp)
ANY360_XDK_BIND(829E8DB8, CrtFinite)

// XAPI's last error (the thread's, through r13).
ANY360_XDK_BIND(82A012C8, XapiGetLastError)
ANY360_XDK_BIND(82A01278, XapiSetLastError)

// The D3D runtime's render state setters, through the device fields of this title's layout (mode_control,
// color_control, depth_control, depth_word, reset_index, wrapping, the blend words, state_dirty).
namespace {
namespace xs = ::any360::host::rexglue::xdk::d3d_state;
namespace xf = ::any360::xdk::d3d_fields;
}  // namespace
ANY360_XDK_BIND(82800338, D3dState<xs::CullMode>)
ANY360_XDK_BIND(82800398, D3dState<xs::AlphaTestEnable>)
ANY360_XDK_BIND(82800858, D3dState<xs::AlphaFunc>)
ANY360_XDK_BIND(82800AA0, D3dState<xs::ZWriteEnable>)
ANY360_XDK_BIND(828003D0, D3dState<xs::BlendEnable>)
ANY360_XDK_BIND(82800760, D3dState<xs::SeparateAlphaBlend>)
ANY360_XDK_BIND(82800368, D3dState<xs::Field<xf::kFillMode>>)
ANY360_XDK_BIND(82800FB8, D3dState<xs::Field<xf::kMultiSampleAntiAlias>>)
ANY360_XDK_BIND(82801900, D3dState<xs::Field<xf::kPrimitiveResetEnable>>)
ANY360_XDK_BIND(82801930, D3dState<xs::Field<xf::kPrimitiveResetIndex>>)
ANY360_XDK_BIND(82800AD0, D3dState<xs::Field<xf::kZFunc>>)
ANY360_XDK_BIND(82800B48, D3dState<xs::Field<xf::kTwoSidedStencilMode>>)
ANY360_XDK_BIND(82800B80, D3dState<xs::Field<xf::kStencilFunc>>)
ANY360_XDK_BIND(82800BB0, D3dState<xs::Field<xf::kStencilFail>>)
ANY360_XDK_BIND(82800C20, D3dState<xs::Field<xf::kStencilPass>>)
ANY360_XDK_BIND(82800BE8, D3dState<xs::Field<xf::kStencilZFail>>)
ANY360_XDK_BIND(82800C50, D3dState<xs::Field<xf::kCcwStencilFunc>>)
ANY360_XDK_BIND(82800C80, D3dState<xs::Field<xf::kCcwStencilFail>>)
ANY360_XDK_BIND(82800CF0, D3dState<xs::Field<xf::kCcwStencilPass>>)
ANY360_XDK_BIND(82800CB8, D3dState<xs::Field<xf::kCcwStencilZFail>>)
ANY360_XDK_BIND(82801958, D3dState<xs::Field<xf::kAlphaToMaskEnable>>)
ANY360_XDK_BIND(82801988, D3dState<xs::Field<xf::kAlphaToMaskOffsets>>)
ANY360_XDK_BIND(82801210, D3dState<xs::Field<xf::kWrap0>>)
ANY360_XDK_BIND(82801320, D3dState<xs::Field<xf::kWrap7>>)
ANY360_XDK_BIND(82801B10, D3dState<xs::Field<xf::kHiZControlBit3>>)
ANY360_XDK_BIND(82801B40, D3dState<xs::Field<xf::kHiZControlBit2>>)
ANY360_XDK_BIND(82801B70, D3dState<xs::Field<xf::kHiZControlBit5>>)
ANY360_XDK_BIND(82801BA0, D3dState<xs::Field<xf::kHiZControlByte1>>)

// XAudio's mix (xdk::XAudioMix): lock 0x8310CAC0, XMemSet sub_82B5E690 steps by the global 0x8307B628; vmaddfp fused
// (Any360's tools/xaudio_bindings.py mirrorsedge). Its ramp sub_82824D10 has another form than the native's.
ANY360_XDK_BIND_XAUDIO_MIX(82824990, 0x8310CAC0, 0x8307B628, kFused)
// XAudio's I3DL2 reverb (xdk::XAudioI3dl2Reverb), build E; vmaddfp fused.
ANY360_XDK_BIND_XAUDIO_I3DL2(82826620, kE, kFused)

// The D3D runtime: resources' type and reference counts, the format block table, the shaders' link.
ANY360_XDK_BIND(827FEC40, D3dState<::any360::host::rexglue::xdk::d3d_state::ResourceType>)
ANY360_XDK_BIND(828106A0, D3dState<::any360::host::rexglue::xdk::d3d_state::FormatBlock>)
ANY360_XDK_BIND(82801570, D3dState<::any360::host::rexglue::xdk::d3d_state::ViewportEnable>)
ANY360_XDK_BIND(82804DD0, D3dState<::any360::host::rexglue::xdk::d3d_state::DrawVerticesUp>)
ANY360_XDK_BIND_WITH(82815D78, D3dDirtyWords, mirrorsedge_d3d::kLayout.command_cursor)
ANY360_XDK_BIND(82806CE8, D3dBufferAppend)
ANY360_XDK_BIND(82810C50, D3dState<::any360::host::rexglue::xdk::d3d_state::TextureDimensions>)
// SetTexture and the sampler filters (min, mag) on this layout (fn-handler's D1 check on Any360 0.1.1298).
ANY360_XDK_BIND(828127E0, D3dState<::any360::host::rexglue::xdk::d3d_state::SetTexture>)
ANY360_XDK_BIND(82801BF0, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerFilter<false>>)
ANY360_XDK_BIND(82801D98, D3dState<::any360::host::rexglue::xdk::d3d_state::SamplerFilter<true>>)
MIRRORSEDGE_BIND_D3D(827FEAE0, ResourceAddRefOrOriginal)
MIRRORSEDGE_BIND_D3D(827FEB58, ResourceReleaseOrOriginal)
MIRRORSEDGE_BIND_D3D(82816A00, LinkShadersOrOriginal)

// DrawVerticesUP's BeginVertices and its copy of the vertices (the CRT's memcpy).
extern "C" void sub_82804938(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_829E37C0(PPCContext& __restrict ctx, uint8_t* base);
[[maybe_unused]] static const bool kDrawUpSet = (::any360::host::rexglue::xdk::d3d_state::g_begin_vertices = &sub_82804938,
                                                 ::any360::host::rexglue::xdk::d3d_state::g_vertex_copy = &sub_829E37C0, true);

// The function D3DResource_Release calls on a resource whose count reached 0.
extern "C" void sub_827FE408(PPCContext& __restrict ctx, uint8_t* base);
[[maybe_unused]] static const bool kDestroyResourceSet =
    (::any360::host::rexglue::d3d_draw::g_runtime.destroy_resource = &sub_827FE408, true);

extern "C" void __imp__sub_827FEC40(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_828106A0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_827FEAE0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_827FEB58(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82816A00(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82801570(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82804DD0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82815D78(PPCContext& __restrict ctx, uint8_t* base);
namespace {
namespace xs = any360::host::rexglue::xdk::d3d_state;
namespace cs = any360::host::rexglue::d3d::state;
}  // namespace
ANY360_D3D_CASE(resource_type, "D3DResource GetType", __imp__sub_827FEC40, State<xs::ResourceType, cs::ResourceTypes>);
ANY360_D3D_CASE(format_block, "Format block", __imp__sub_828106A0, State<xs::FormatBlock, cs::FormatBlocks>);
ANY360_D3D_CASE(resource_addref, "Resource AddRef", __imp__sub_827FEAE0, state::ResourceRefCountCase<false>);
ANY360_D3D_CASE(resource_release, "Resource Release", __imp__sub_827FEB58, state::ResourceRefCountCase<true>);
ANY360_D3D_CASE(shader_link, "shader link", __imp__sub_82816A00, state::ShaderLink);
ANY360_D3D_CASE(viewport_enable, "ViewportEnable", __imp__sub_82801570, State<xs::ViewportEnable, cs::ViewportEnable>);
ANY360_D3D_CASE(draw_vertices_up, "DrawVerticesUP", __imp__sub_82804DD0, State<xs::DrawVerticesUp, cs::DrawUps>);
ANY360_D3D_CASE(dirty_words, "dirty words", __imp__sub_82815D78, DirtyUpload<48, true>);

// The recording buffer's append (xdk::D3dBufferAppend, 82806CE8): r3 the buffer {+0 data, +4 used, +8 capacity,
// +12 most used, +16 error}, r4 the source (0: nothing to copy), r5 the bytes. All of it in the case's scratch, the
// buffer, the destination and the source apart (the replacement declines overlaps): copies that fit, a capacity of 0
// (counting only), one exactly full, one a byte short (the error), no source; r3 compared.
namespace any360::host::rexglue::d3d {
struct MirrorsEdgeBufferAppend {
  static bool Native(PPCContext& ctx, uint8_t*) {
    uint32_t r3;
    if (!any360::xdk::D3dBufferAppend(SelfTestMemory(), ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, r3)) return false;
    ctx.r3.u64 = r3;
    return true;
  }
  static void Setup(CallSetup& s, PPCContext& ctx) {
    std::mt19937_64& rng = *s.rng;
    const uint32_t buffer = s.scratch + 0x40 + 4 * uint32_t(rng() % 16);
    const uint32_t data = s.scratch + 0x1000 + uint32_t(rng() % 16);
    const uint32_t used = rng() % 4 == 0 ? 0 : uint32_t(rng() % 0x10000);
    uint32_t bytes = 0;
    switch (rng() % 4) {
      case 0: bytes = uint32_t(rng() % 16); break;
      case 1: bytes = uint32_t(rng() % 256); break;
      case 2: bytes = uint32_t(rng() % 4096); break;
      default: bytes = uint32_t(rng() % 0x8000); break;
    }
    uint32_t capacity = 0;
    switch (rng() % 6) {
      case 0: capacity = 0; break;
      case 1: capacity = used + bytes; break;
      case 2: capacity = used + bytes ? used + bytes - 1 : 0; break;
      case 3: capacity = uint32_t(rng() % 0x20000); break;
      default: capacity = 0x20000; break;
    }
    uint32_t most = 0;
    switch (rng() % 3) {
      case 0: most = used; break;
      case 1: most = used + bytes + uint32_t(rng() % 64); break;
      default: most = uint32_t(rng() % 0x20000); break;
    }
    Put32(s, buffer + 0, data);
    Put32(s, buffer + 4, used);
    Put32(s, buffer + 8, capacity);
    Put32(s, buffer + 12, most);
    Put32(s, buffer + 16, rng() % 2 ? 0 : uint32_t(rng()));
    ctx.r3.u64 = buffer;
    ctx.r4.u64 = rng() % 8 == 0 ? 0 : s.scratch + 0x20000 + uint32_t(rng() % 0x1000);
    ctx.r5.u64 = bytes;
  }
  static constexpr const char* (*Differs)(const PPCContext&, const PPCContext&) = nullptr;
};
}  // namespace any360::host::rexglue::d3d
extern "C" void __imp__sub_82806CE8(PPCContext& __restrict ctx, uint8_t* base);
ANY360_D3D_CASE(buffer_append, "buffer append", __imp__sub_82806CE8, MirrorsEdgeBufferAppend);
