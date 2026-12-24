// Functions of the XDK's libraries done by Any360's host code (any360/host/xdk_natives.h, any360/host/d3d_draw.h)
// instead of their recompiled code, beside the C runtime functions and the D3D GPU wait step any360_bind_xdk_crt
// finds and the CreateTexture any360_bind_d3d_textures finds (CMakeLists.txt). Each binding keeps the function's own
// code as its fallback; --any360_xdk_natives=false runs the functions' own code alone. Each address is the function
// Any360's tools/native_recognise.py recognises (exact or layout match) as one another title binds (db/xdk.json).
// The D3D natives read the device's fields through this runtime's layout (d3d_layout.h, which any360_d3d_layout
// writes at build time from Any360's titles/sonic06/d3d_layout.json); one that reads a field the layout does not map
// declines to the title's code.
#include "any360/host/d3d_cases.h"
#include "any360/host/d3d_draw.h"
#include "any360/host/d3d_selftest.h"
#include "any360/host/xdk_natives.h"
#include "d3d_layout.h"

// The D3D device layout of this title's runtime, set before the title's first D3D call.
[[maybe_unused]] static const bool kD3dLayoutSet =
    (::any360::host::rexglue::xdk::SetD3dLayout(sonic06_d3d::kLayout), true);

// The guest function at `address` runs Any360's D3D handler `handler` (any360::host::rexglue::d3d_draw), with its
// own code as the fallback.
#define SONIC06_BIND_D3D(address, handler)                                                                  \
  extern "C" void __imp__sub_##address(PPCContext& __restrict ctx, uint8_t* base);                         \
  extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base) {                               \
    ::any360::host::rexglue::d3d_draw::handler(ctx, base, &__imp__sub_##address);                          \
  }

namespace {
namespace xs = ::any360::host::rexglue::xdk::d3d_state;
namespace df = ::any360::xdk::d3d_fields;
using ::any360::xdk::D3dBlendField;
}  // namespace

// The C runtime functions tools/xdk_crt.py does not find by signature here.
ANY360_XDK_BIND(826F1330, CrtFinite)
ANY360_XDK_BIND(826E7CF0, CrtGetExp)
ANY360_XDK_BIND(826F1350, CrtIsnan)
ANY360_XDK_BIND(826E7CC8, CrtSetExp)
ANY360_XDK_BIND(826E7D40, CrtSptype)
ANY360_XDK_BIND(826E49D0, CrtStrchr)
ANY360_XDK_BIND(826DFCE0, CrtStrncpy)
ANY360_XDK_BIND(826DFBF0, CrtStrrchr)
ANY360_XDK_BIND(826E54B8, CrtStrncat)
ANY360_XDK_BIND(826E42E0, CrtTolower)
ANY360_XDK_BIND(826E44B8, CrtToupper)
ANY360_XDK_BIND(826E2100, CrtWcslen)
ANY360_XDK_BIND(82914C78, CrtWcsncpy)
ANY360_XDK_BIND(826DF680, CrtMemcpy)

// asin and atan2, with their coefficient tables.
static constexpr ::any360::xdk::CrtAsinBuild kAsin{0x82B8DB70};
ANY360_XDK_BIND_WITH(826E02A8, CrtAsin, kAsin)
static constexpr ::any360::xdk::CrtAtan2Build kAtan2{0x82B8DBF0};
ANY360_XDK_BIND_WITH(826E0460, CrtAtan2, kAtan2)

// XAPI: the last error, and XMemCpy with its byte step global (0x82B8F158).
ANY360_XDK_BIND(82537D98, XapiGetLastError)
ANY360_XDK_BIND(82537D48, XapiSetLastError)
ANY360_XDK_BIND_WITH(826FC568, XMemCpy, 0x82B8F158u)

// XAudio (tools/xaudio_bindings.py sonic06): the mix with its lock 0x82D3B048 and XMemSet's step global 0x82B8F15C,
// its ramp (form A), the I3DL2 reverb (build D), all on fused vmaddfp; the I3DL2 process under the mix's lock calling
// that reverb; the block fills.
ANY360_XDK_BIND_XAUDIO_MIX(82565760, 0x82D3B048, 0x82B8F15C, kFused)
ANY360_XDK_BIND_XAUDIO_MIX_RAMP(82565638, kA, kFused)
ANY360_XDK_BIND_XAUDIO_I3DL2(82562E70, kD, kFused)
ANY360_XDK_BIND_XAUDIO_I3DL2_PROCESS(82564590, 0x82D3B048, 82562E70)
// XAudio's XMA submit, with its stack slots (r3 at r1 + 20, the last context at r1 - 16).
ANY360_XDK_BIND_XAUDIO_XMA_SUBMIT(8255CF10, kSpills)
ANY360_XDK_BIND_WITH(82566BC0, XAudioFill, 256u)
ANY360_XDK_BIND_WITH(82566A88, XAudioFill, 512u)
ANY360_XDK_BIND_WITH(82566C28, XAudioFill, 1024u)
ANY360_XDK_BIND_WITH(82566B58, XAudioFill, 2048u)
ANY360_XDK_BIND_WITH(82566C90, XAudioFill, 4096u)

// libpng's row filter and zlib's inflate_fast, D3DX's copies.
ANY360_XDK_BIND(82723230, PngReadFilterRow)
ANY360_XDK_BIND(8272F088, ZlibInflateFast)

// The D3D runtime: command buffer writers.
ANY360_XDK_BIND(825455F0, D3dBufferAppend)
ANY360_XDK_BIND(8253E260, D3dState<xs::Reserve>)
ANY360_XDK_BIND(825466E8, D3dState<xs::GpuBeginShaderConstantF4>)
ANY360_XDK_BIND(82546818, D3dSetShaderConstants)
ANY360_XDK_BIND_WITH(8253F5B8, D3dDirtyConstants, sonic06_d3d::kLayout.command_cursor)
ANY360_XDK_BIND_WITH(8253F218, D3dDirtyWords, sonic06_d3d::kLayout.command_cursor)
ANY360_XDK_BIND(8253E798, D3dState<xs::FlushCpuRange>)

// Resources: type, format block, dimensions, level sizes, reference counts.
ANY360_XDK_BIND(8253AE08, D3dState<xs::ResourceType>)
ANY360_XDK_BIND(82538DD0, D3dState<xs::FormatBlock>)
ANY360_XDK_BIND(82538C98, D3dState<xs::TextureDimensions>)
ANY360_XDK_BIND(82538F78, D3dState<xs::TextureLevelBytes>)
SONIC06_BIND_D3D(8253B3C0, ResourceAddRefOrOriginal)
SONIC06_BIND_D3D(8253B438, ResourceReleaseOrOriginal)

// The function D3DResource_Release calls on a resource whose count reached 0.
extern "C" void sub_8253AE98(PPCContext& __restrict ctx, uint8_t* base);
[[maybe_unused]] static const bool kDestroyResourceSet =
    (::any360::host::rexglue::d3d_draw::g_runtime.destroy_resource = &sub_8253AE98, true);

// DrawVerticesUP, its BeginVertices and its copy of the vertices (the CRT's memcpy).
ANY360_XDK_BIND(826FE5C0, D3dState<xs::DrawVerticesUp>)
extern "C" void sub_826FE108(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_826DF680(PPCContext& __restrict ctx, uint8_t* base);
[[maybe_unused]] static const bool kDrawUpSet =
    (xs::g_begin_vertices = &sub_826FE108, xs::g_vertex_copy = &sub_826DF680, true);

// The D3D self-test's cases (--any360_d3d_selftest): each function against its own code on generated inputs.
namespace {
namespace cs = ::any360::host::rexglue::d3d::state;
}  // namespace
ANY360_D3D_CASE(resource_addref, "Resource AddRef", __imp__sub_8253B3C0, state::ResourceRefCountCase<false>);
ANY360_D3D_CASE(resource_release, "Resource Release", __imp__sub_8253B438, state::ResourceRefCountCase<true>);
ANY360_D3D_CASE(draw_vertices_up, "DrawVerticesUP", __imp__sub_826FE5C0, State<xs::DrawVerticesUp, cs::DrawUps>);
ANY360_D3D_CASE(texture_level_bytes, "Texture level bytes", __imp__sub_82538F78,
                State<xs::TextureLevelBytes, cs::TextureLevelInputs>);
ANY360_D3D_CASE(reserve, "Reserve", __imp__sub_8253E260, State<xs::Reserve, cs::ReserveInputs>);
ANY360_D3D_CASE(begin_shader_constant_f4, "GpuBeginShaderConstantF4", __imp__sub_825466E8,
                State<xs::GpuBeginShaderConstantF4, cs::ShaderConstantF4Inputs>);
ANY360_D3D_CASE(set_shader_constants, "D3D set shader constants", __imp__sub_82546818, SetShaderConstants);
ANY360_D3D_CASE(dirty_constants, "D3D dirty constants", __imp__sub_8253F5B8,
                DirtyUpload<40, false>);
ANY360_D3D_CASE(dirty_words, "D3D dirty words", __imp__sub_8253F218,
                DirtyUpload<40, true>);
// The recording buffer's append (xdk::D3dBufferAppend, 825455F0): r3 the buffer {+0 data, +4 used, +8 capacity,
// +12 most used, +16 error}, r4 the source (0: nothing to copy), r5 the bytes. All of it in the case's scratch, the
// buffer, the destination and the source apart (the replacement declines overlaps): copies that fit, a capacity of 0
// (counting only), one exactly full, one a byte short (the error), no source; r3 compared.
namespace any360::host::rexglue::d3d {
struct BufferAppendCase {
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
extern "C" void __imp__sub_825455F0(PPCContext& __restrict ctx, uint8_t* base);
ANY360_D3D_CASE(buffer_append, "buffer append", __imp__sub_825455F0, BufferAppendCase);

// Render state setters.
ANY360_XDK_BIND(825414A0, D3dState<xs::BlendEnable>)
ANY360_XDK_BIND(82541830, D3dState<xs::SeparateAlphaBlend>)
ANY360_XDK_BIND(82541530, D3dState<xs::BlendField<D3dBlendField::kColorOperation>>)
ANY360_XDK_BIND(825416E0, D3dState<xs::BlendField<D3dBlendField::kAlphaOperation>>)
ANY360_XDK_BIND(825415C0, D3dState<xs::BlendField<D3dBlendField::kColorSource>>)
ANY360_XDK_BIND(82541750, D3dState<xs::BlendField<D3dBlendField::kAlphaSource>>)
ANY360_XDK_BIND(82541650, D3dState<xs::BlendField<D3dBlendField::kColorDestination>>)
ANY360_XDK_BIND(825417C0, D3dState<xs::BlendField<D3dBlendField::kAlphaDestination>>)
ANY360_XDK_BIND(82541930, D3dState<xs::AlphaFunc>)
ANY360_XDK_BIND(82542A10, D3dState<xs::Field<df::kAlphaToMaskEnable>>)
ANY360_XDK_BIND(82542A40, D3dState<xs::Field<df::kAlphaToMaskOffsets>>)
ANY360_XDK_BIND(82541400, D3dState<xs::CullMode>)
ANY360_XDK_BIND(82541430, D3dState<xs::Field<df::kFillMode>>)
ANY360_XDK_BIND(82541F58, D3dState<xs::DepthBias>)
ANY360_XDK_BIND(82541E90, D3dState<xs::SlopeScaleDepthBias>)
ANY360_XDK_BIND(82541AC0, D3dState<xs::ZWriteEnable>)
ANY360_XDK_BIND(82541BB8, D3dState<xs::Field<df::kStencilFunc>>)
ANY360_XDK_BIND(82541C68, D3dState<xs::Field<df::kStencilPass>>)
ANY360_XDK_BIND(82541C98, D3dState<xs::Field<df::kCcwStencilFunc>>)
ANY360_XDK_BIND(82541D48, D3dState<xs::Field<df::kCcwStencilPass>>)
ANY360_XDK_BIND(82542000, D3dState<xs::Field<df::kMultiSampleAntiAlias>>)
ANY360_XDK_BIND(825429C0, D3dState<xs::Field<df::kPrimitiveResetEnable>>)
ANY360_XDK_BIND(825425D0, D3dState<xs::ViewportEnable>)
ANY360_XDK_BIND(82542B98, D3dState<xs::Field<df::kHiZControlBit2>>)
ANY360_XDK_BIND(82542B68, D3dState<xs::Field<df::kHiZControlBit3>>)
ANY360_XDK_BIND(82542BC8, D3dState<xs::Field<df::kHiZControlBit5>>)
ANY360_XDK_BIND(82542BF8, D3dState<xs::Field<df::kHiZControlByte1>>)
ANY360_XDK_BIND(82543CF0, D3dState<xs::SetClipPlane>)
ANY360_XDK_BIND(82543AC8, D3dState<xs::SetVertexDeclaration>)
