// GPL-3.0-only. Linked to the pinned upstream renderer via generated glue.
extern "C" bool gs_rdp_init(GFX_INFO info) {
    if (processor || !Context::init_loader(nullptr)) return false;
    try {
        context = std::make_unique<Vulkan::Context>();
        if (!context->init_instance_and_device(nullptr, 0, nullptr, 0)) {
            context.reset();
            return false;
        }
        device = std::make_unique<Vulkan::Device>();
        device->set_context(*context);
        gfx_info = info;
        rdp_device = {};
        processor = new RDP::CommandProcessor(*device, gfx_info.RDRAM, 0,
            gfx_info.RDRAM_SIZE, gfx_info.RDRAM_SIZE / 2,
            RDP::COMMAND_PROCESSOR_FLAG_HOST_VISIBLE_HIDDEN_RDRAM_BIT |
            RDP::COMMAND_PROCESSOR_FLAG_HOST_VISIBLE_TMEM_BIT);
        if (!processor->device_is_supported()) {
            delete processor;
            processor = nullptr;
            device.reset();
            context.reset();
            return false;
        }
        g_tmem = processor->get_tmem();
        g_hidden_rdram = processor->begin_read_hidden_rdram();
        if (!g_tmem || !g_hidden_rdram ||
            !processor->set_texture_load_snapshot_filter(texture_load_snapshot_filter)) {
            delete processor;
            processor = nullptr;
            device.reset();
            context.reset();
            return false;
        }
        synchronous_rdram_uploads = !processor->is_rdram_host_coherent();
        rdram_tracker.reset(gfx_info.RDRAM_SIZE,
            synchronous_rdram_uploads ? RDP::ImplementationConstants::IncoherentPageSize : 0);
        if (synchronous_rdram_uploads)
            processor->set_rdram_write_mask_clear_callback(
                [](uint32_t page, uint64_t completed) {
                    rdram_tracker.retire_readback_writes(page, completed);
                });
        color_access = {};
        depth_reads = {};
        depth_writes = {};
        colors.clear();
        frame_width = frame_height = 0;
        return true;
    } catch (...) {
        delete processor;
        processor = nullptr;
        device.reset();
        context.reset();
        return false;
    }
}

extern "C" void gs_rdp_close() {
    delete processor;
    processor = nullptr;
    device.reset();
    context.reset();
    g_tmem = g_hidden_rdram = nullptr;
    colors.clear();
    colors.shrink_to_fit();
    frame_width = frame_height = 0;
}

extern "C" bool gs_rdp_scanout(const uint32_t *vi) {
    try {
        for (unsigned i = 0; i < VI_REGS_COUNT; i++)
            processor->set_vi_register(RDP::VIRegister(i), vi[i]);
        RDP::ScanoutOptions opts = {};
        opts.persist_frame_on_invalid_input = false;
        processor->scanout_sync(colors, frame_width, frame_height, opts);
        processor->begin_frame_context();
        return true;
    } catch (...) {
        return false;
    }
}

extern "C" const uint8_t *gs_rdp_frame(uint32_t *width, uint32_t *height) {
    *width = frame_width;
    *height = frame_height;
    return reinterpret_cast<const uint8_t *>(colors.data());
}

extern "C" void gs_rdp_idle() {
    if (processor) processor->idle();
}

extern "C" bool gs_rdp_validate(const uint8_t *ptr, size_t len) {
    if (!processor || len != rdp_state_size()) return false;
    auto state = std::make_unique<RDP_DEVICE>();
    memcpy(state.get(), ptr, sizeof(RDP_DEVICE));
    unsigned limit = sizeof(state->cmd_data) / (2 * sizeof(uint32_t));
    return state->cmd_cur >= 0 && state->cmd_ptr >= 0
        && state->cmd_cur <= state->cmd_ptr && unsigned(state->cmd_ptr) < limit
        && state->cycle_type <= 3
        && state->frame_buffer_info.framebuffer_pixel_size <= 3
        && state->frame_buffer_info.texture_pixel_size <= 3;
}

extern "C" bool gs_rdp_restore(GFX_INFO info, const uint8_t *ptr, size_t len) {
    if (!gs_rdp_validate(ptr, len) || info.RDRAM_SIZE != gfx_info.RDRAM_SIZE
        || info.RDRAM != gfx_info.RDRAM) return false;
    processor->idle();
    rdp_load_state(info, ptr, len);
    processor->end_write_hidden_rdram();
    rdram_tracker.reset(gfx_info.RDRAM_SIZE,
        synchronous_rdram_uploads ? RDP::ImplementationConstants::IncoherentPageSize : 0);
    color_access = {};
    depth_reads = {};
    depth_writes = {};
    colors.clear();
    frame_width = frame_height = 0;
    return true;
}
