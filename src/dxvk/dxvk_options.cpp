#include "dxvk_options.h"

namespace dxvk {

  DxvkOptions::DxvkOptions(const Config& config) {
    enableDebugUtils      = config.getOption<bool>    ("dxvk.enableDebugUtils",       false);
    enableStateCache      = config.getOption<bool>    ("dxvk.enableStateCache",       true);
    numCompilerThreads    = config.getOption<int32_t> ("dxvk.numCompilerThreads",     0);
    useRawSsbo            = config.getOption<Tristate>("dxvk.useRawSsbo",             Tristate::Auto);
    shrinkNvidiaHvvHeap   = config.getOption<Tristate>("dxvk.shrinkNvidiaHvvHeap",    Tristate::Auto);
    hud                   = config.getOption<std::string>("dxvk.hud", "");
    hideIntegratedGraphics = config.getOption<bool>   ("dxvk.hideIntegratedGraphics", false);
    deviceFilter          = config.getOption<std::string>("dxvk.deviceFilter",        "");
    tilerMode             = config.getOption<Tristate>("dxvk.tilerMode",              Tristate::Auto);
    fragmentBarriers      = config.getOption<Tristate>("dxvk.fragmentBarriers",       Tristate::Auto);
    deferRenderPasses     = config.getOption<Tristate>("dxvk.deferRenderPasses",      Tristate::Auto);
    descriptorSetCache    = config.getOption<Tristate>("dxvk.descriptorSetCache",     Tristate::Auto);
    relaxedBufferRobustness = config.getOption<Tristate>("dxvk.relaxedBufferRobustness", Tristate::Auto);
    eventQueryAtSubmit    = config.getOption<Tristate>("dxvk.eventQueryAtSubmit",     Tristate::Auto);
    presentLatestReady    = config.getOption<Tristate>("dxvk.presentLatestReady",     Tristate::Auto);
    dynamicPipelineState  = config.getOption<Tristate>("dxvk.dynamicPipelineState",   Tristate::Auto);
    msaaReloadBias        = config.getOption<Tristate>("dxvk.msaaReloadBias",         Tristate::Auto);
    disableAlphaToCoverage = config.getOption<bool>("dxvk.disableAlphaToCoverage",    false);
    pipelineCache         = config.getOption<Tristate>("dxvk.pipelineCache",          Tristate::Auto);
    precompileStateCache  = config.getOption<Tristate>("dxvk.precompileStateCache",   Tristate::Auto);
    zeroMappedMemory      = config.getOption<bool>("dxvk.zeroMappedMemory", false);
    lowerSinCos           = config.getOption<Tristate>("dxvk.lowerSinCos",            Tristate::Auto);
    auto budget = config.getOption<int32_t>("dxvk.maxMemoryBudget", 0);
    maxMemoryBudget = VkDeviceSize(std::max(budget, 0)) << 20u;
    shaderCompilationMethod = config.getOption<std::string>("dxvk.shaderCompilationMethod", "dyasync");
    framePace        = config.getOption<std::string>("dxvk.framePace", "");
    lowLatencyOffset  = config.getOption<int32_t>     ("dxvk.lowLatencyOffset", 0);
    numShaderCompilerThreads = config.getOption<int32_t>("dxvk.numShaderCompilerThreads", 0);
  }

}
