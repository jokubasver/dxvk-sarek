#pragma once

#include "../dxvk/dxvk_device.h"
#include "../d3d9/d3d9_options.h"

namespace dxvk {

  class D3D9DeviceEx;
  struct D3D9Options;

  struct DxsoOptions {
    DxsoOptions();
    DxsoOptions(D3D9DeviceEx* pDevice, const D3D9Options& options);

    /// Use a SPIR-V extension to implement D3D-style discards
    bool useDemoteToHelperInvocation = false;

    /// Use subgroup operations to discard fragment
    /// shader invocations if derivatives remain valid.
    bool useSubgroupOpsForEarlyDiscard = false;

    /// True:  Copy our constant set into UBO if we are relative indexing ever.
    /// False: Copy our constant set into UBO if we are relative indexing at the start of a defined constant
    /// Why?:  In theory, FXC should never generate code where this would be an issue.
    bool strictConstantCopies;

    /// Whether to emulate d3d9 float behaviour using clampps
    /// True:  Perform emulation to emulate behaviour (ie. anything * 0 = 0)
    /// False: Don't do anything.
    D3D9FloatEmulation d3d9FloatEmulation;

    /// Whether or not we should care about pow(0, 0) = 1
    bool strictPow;

    /// Work around a NV driver quirk
    /// Fixes flickering/z-fighting in some games.
    bool invariantPosition;

    /// Always use a spec constant to determine sampler type (instead of just in PS 1.x)
    /// Works around a game bug in Halo CE where it gives cube textures to 2d/volume samplers
    bool forceSamplerTypeSpecConstants;

    /// Give each sampler image variable its own binding
    bool splitSamplerSlots = false;

    /// Should the SWVP float constant buffer be a SSBO (because of the size on NV)
    bool vertexFloatConstantBufferAsSSBO;

    /// Should we make our Mads a FFma or do it the long way with an FMul and an FAdd?
    /// This solves some rendering bugs in games that have z-pass shaders which
    /// don't match entirely to the regular vertex shader in this way.
    bool longMad;

    /// Workaround for games using alpha test == 1.0, etc due to wonky interpolation or
    /// misc. imprecision on some vendors
    bool alphaTestWiggleRoom;

    /// Whether or not we can rely on robustness2 to handle oob constant access
    bool robustness2Supported;

    /// Whether runtime to apply Dref scaling for depth textures of specified bit depth
    /// (24: D24S8, 16: D16, 0: Disabled). This allows compatability with games
    /// that expect a different depth test range, which was typically a D3D8 quirk on
    /// early NVIDIA hardware.
    int32_t drefScaling = 0;

    /// Whether vertex shaders may emit ClipDistance builtins.
    bool enableClipDistance = false;

    /// Without ClipDistance: vertex shaders write the distances to the
    /// first caps::MaxEmulatedClipPlanes planes to a varying and pixel
    /// shaders discard fragments behind one, both under the
    /// ClipPlaneEmulation spec constant.
    bool emulateClipDistance = false;

    /// Use a Taylor approximation for sin/cos instead of the
    /// native GLSL.std.450 Sin/Cos instructions.
    bool sincosEmulation = false;

    /// Pixel shader variant that writes colour 0 through an sRGB view as if
    /// sRGB writes were off: blending happens in the shader in gamma space,
    /// see DxsoSrgbBlendKey. 0 for a regular shader.
    uint32_t srgbBlendKey = 0;

    /// Vertex shader variant for instanced prop draws, see
    /// DxsoPropInstancing. 0 for a regular shader.
    uint32_t propInstancing = 0;
  };


  /**
   * \brief Instanced prop vertex shader variants
   *
   * The instance buffer (computePropInstanceSlotId) holds, in vec4 units:
   * a header (base vertex, vertex count, first colour as a uint index,
   * first lighting vec4, as uint bits), then three model-to-world rows per
   * instance, then 26 lighting vec4s per instance (dynamic props), then one
   * packed RGBA8 colour per vertex per instance (static props).
   * The variant reads the model matrix constants c58-c60 from the instance's
   * rows, and either the baked vertex colour (COLOR1) from the instance's
   * colours or the vertex lighting constants c21-c46 from its lighting.
   */
  enum DxsoPropInstancing : uint32_t {
    DxsoPropInstancingNone    = 0,
    DxsoPropInstancingStatic  = 1,
    DxsoPropInstancingDynamic = 2,
  };

  constexpr uint32_t DxsoPropModelConstFirst    = 58;
  constexpr uint32_t DxsoPropLightingConstFirst = 21;
  constexpr uint32_t DxsoPropLightingConstCount = 26;


  /**
   * \brief Blend state of a gamma-space blending shader variant
   *
   * Packed Vulkan blend factors and ops of colour attachment 0.
   */
  struct DxsoSrgbBlendKey {
    uint32_t valid      : 1;
    uint32_t blend      : 1;
    uint32_t colorSrc   : 5;
    uint32_t colorDst   : 5;
    uint32_t colorOp    : 3;
    uint32_t alphaSrc   : 5;
    uint32_t alphaDst   : 5;
    uint32_t alphaOp    : 3;
    uint32_t reserved   : 4;

    uint32_t pack() const {
      uint32_t result;
      std::memcpy(&result, this, sizeof(result));
      return result;
    }

    static DxsoSrgbBlendKey unpack(uint32_t key) {
      DxsoSrgbBlendKey result;
      std::memcpy(&result, &key, sizeof(result));
      return result;
    }
  };

  static_assert(sizeof(DxsoSrgbBlendKey) == sizeof(uint32_t));

}
