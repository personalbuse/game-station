static RDP::CommandProcessor *processor = nullptr;
static RDP_DEVICE rdp_device = {};
static GFX_INFO gfx_info = {};
static std::unique_ptr<Vulkan::Context> context;
static std::unique_ptr<Vulkan::Device> device;
static std::vector<RDP::RGBA> colors;
static unsigned frame_width, frame_height;
