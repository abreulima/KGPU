#include <cstddef>
#define WEBGPU_CPP_IMPLEMENTATION

#include <GLFW/glfw3.h>
#include <glfw3webgpu.h>
#include <webgpu/webgpu.h>
#include <webgpu/webgpu.hpp>
#include <iostream>

wgpu::RenderPipeline CreatePipeline(wgpu::Device *device, wgpu::TextureFormat texture_format)
{
    const char* shaderSource = R"(
    @vertex
    fn vs_main(@builtin(vertex_index) in_vertex_index: u32) -> @builtin(position) vec4f {
	var p = vec2f(0.0, 0.0);
	if (in_vertex_index == 0u) {
		p = vec2f(-0.5, -0.5);
	} else if (in_vertex_index == 1u) {
		p = vec2f(0.5, -0.5);
	} else {
		p = vec2f(0.0, 0.5);
	}
	return vec4f(p, 0.0, 1.0);
    }

    @fragment
    fn fs_main() -> @location(0) vec4f {
	return vec4f(0.0, 0.4, 1.0, 1.0);
    }
    )";

    //wgpu::RenderPipeline pipe;

    wgpu::ShaderModuleDescriptor shader_desc = {};
    shader_desc.hintCount = 0;
    shader_desc.hints = nullptr;

    wgpu::ShaderModuleWGSLDescriptor shader_code_desc;
    shader_code_desc.chain.next = nullptr;
    shader_code_desc.chain.sType = wgpu::SType::ShaderModuleWGSLDescriptor;

    shader_desc.nextInChain = &shader_code_desc.chain;

    shader_code_desc.code = shaderSource;
    wgpu::ShaderModule shader_module = device->createShaderModule(shader_desc);

    wgpu::RenderPipelineDescriptor render_pipeline_desc = {};
    render_pipeline_desc.vertex.bufferCount = 0;
    render_pipeline_desc.vertex.buffers = nullptr;

    render_pipeline_desc.vertex.module = shader_module;
    render_pipeline_desc.vertex.entryPoint = "vs_main";
    render_pipeline_desc.vertex.constantCount = 0;
    render_pipeline_desc.vertex.constants = nullptr;

    render_pipeline_desc.primitive.topology = wgpu::PrimitiveTopology::TriangleList;
    render_pipeline_desc.primitive.stripIndexFormat = wgpu::IndexFormat::Undefined;
    render_pipeline_desc.primitive.frontFace = wgpu::FrontFace::CCW;
    render_pipeline_desc.primitive.cullMode = wgpu::CullMode::None;


    wgpu::FragmentState fragment_state;
    fragment_state.module = shader_module;
    fragment_state.entryPoint = "fs_main";
    fragment_state.constantCount = 0;
    fragment_state.constants = nullptr;

    wgpu::BlendState blend_state;
    blend_state.color.srcFactor = wgpu::BlendFactor::SrcAlpha;
    blend_state.color.dstFactor = wgpu::BlendFactor::OneMinusSrcAlpha;
    blend_state.color.operation = wgpu::BlendOperation::Add;

    blend_state.alpha.srcFactor = wgpu::BlendFactor::Zero;
    blend_state.alpha.dstFactor = wgpu::BlendFactor::One;
    blend_state.alpha.operation = wgpu::BlendOperation::Add;

    wgpu::ColorTargetState color_target;
    color_target.format = texture_format;
    color_target.blend = &blend_state;
    color_target.writeMask = wgpu::ColorWriteMask::All;

    fragment_state.targetCount = 1;
    fragment_state.targets = &color_target;

    render_pipeline_desc.fragment = &fragment_state;
    render_pipeline_desc.depthStencil = nullptr;
    render_pipeline_desc.multisample.count = 1;
    render_pipeline_desc.multisample.mask = ~0u;
    render_pipeline_desc.multisample.alphaToCoverageEnabled = false;
    render_pipeline_desc.layout = nullptr;

    wgpu::RenderPipeline pipeline = device->createRenderPipeline(render_pipeline_desc);

    return (pipeline);
}


int main()
{


    glfwInit();
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    GLFWwindow *window = glfwCreateWindow(800, 600, "Hello", NULL, NULL);
    if (!window)
    {
        std::cerr << "Failed to create window\n";
    }

    wgpu::InstanceDescriptor desc = {};
    wgpu::Instance instance = wgpu::createInstance(desc);
    if (!instance)
    {
        std::cerr << "Failed to create instance.\n";
    }

    WGPUSurface surface = glfwGetWGPUSurface(instance, window);
    if (!surface)
    {
        std::cerr << "Failed to create surface\n";
    }

    wgpu::RequestAdapterOptions opts = {};
    wgpu::Adapter adapter = instance.requestAdapter(opts);
    if (!adapter)
    {
        std::cerr << "Failed to quest adapter (graphics card).\n";
    }

    wgpu::DeviceDescriptor device_desc = {};
    wgpu::Device device = adapter.requestDevice(device_desc);
    if (!device)
    {
        std::cerr << "Failed to request device.\n";
    }

    wgpu::Queue queue = device.getQueue();
    if (!queue)
    {
        std::cerr << "Failed to get queue\n";
    }

    wgpu::SurfaceConfiguration surface_config = {};
    surface_config.nextInChain = nullptr;
    surface_config.width = 800;
    surface_config.height = 600;
    surface_config.usage = wgpu::TextureUsage::RenderAttachment;
    surface_config.format = wgpuSurfaceGetPreferredFormat(surface, adapter);

    // No particular view format
    surface_config.viewFormatCount = 0;
    surface_config.viewFormats = nullptr;
    surface_config.device = device;
    surface_config.presentMode = wgpu::PresentMode::Fifo;
    surface_config.alphaMode = wgpu::CompositeAlphaMode::Auto;

    wgpuSurfaceConfigure(surface, &surface_config);

    wgpu::RenderPipeline pipeline = CreatePipeline(&device, surface_config.format);


    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        wgpu::SurfaceTexture surface_texture;
        wgpuSurfaceGetCurrentTexture(surface, &surface_texture);

        if (surface_texture.status != wgpu::SurfaceGetCurrentTextureStatus::Success)
            continue ;

        wgpu::TextureViewDescriptor texture_view_desc = {};
        texture_view_desc.nextInChain = nullptr;
        texture_view_desc.label = "Surface Texture View";
        texture_view_desc.format = wgpuTextureGetFormat(surface_texture.texture);
        texture_view_desc.dimension = wgpu::TextureViewDimension::_2D;
        texture_view_desc.baseMipLevel = 0;
        texture_view_desc.mipLevelCount = 1;
        texture_view_desc.baseArrayLayer = 0;
        texture_view_desc.arrayLayerCount = 1;
        texture_view_desc.aspect = wgpu::TextureAspect::All;

        wgpu::TextureView target_view = wgpuTextureCreateView(surface_texture.texture, &texture_view_desc);

        if (!target_view)
            continue ;

        wgpu::CommandEncoderDescriptor command_encoder_desc = {};
        command_encoder_desc.nextInChain = nullptr;
        command_encoder_desc.label = "My Command";
        wgpu::CommandEncoder encoder = device.createCommandEncoder(command_encoder_desc);
        if (!encoder)
        {
            std::cerr << "Failed to create encoder.\n";
        }

        wgpu::RenderPassDescriptor render_pass_desc = {};
        render_pass_desc.nextInChain = nullptr;

        wgpu::RenderPassColorAttachment render_pass_color_att = {};
        render_pass_color_att.view = target_view;
        render_pass_color_att.resolveTarget = nullptr;
        render_pass_color_att.loadOp = wgpu::LoadOp::Clear;
        render_pass_color_att.storeOp = wgpu::StoreOp::Store;
        render_pass_color_att.clearValue = wgpu::Color{1.0, 0.0, 1.0, 1.0};

        render_pass_desc.colorAttachmentCount = 1;
        render_pass_desc.colorAttachments = &render_pass_color_att;
        render_pass_desc.depthStencilAttachment = nullptr;
        render_pass_desc.timestampWrites = nullptr;

        wgpu::RenderPassEncoder render_pass = encoder.beginRenderPass(render_pass_desc);
        render_pass.setPipeline(pipeline);
        render_pass.draw(3, 1, 0, 0);
        render_pass.end();
        render_pass.release();

        wgpu::CommandBufferDescriptor cmd_buffer_descriptor = {};
        cmd_buffer_descriptor.nextInChain = nullptr;
        cmd_buffer_descriptor.label = "Command Buffer";
        wgpu::CommandBuffer command = encoder.finish(cmd_buffer_descriptor);
        encoder.release();

        queue.submit(1, &command);
        command.release();

        wgpuSurfacePresent(surface);
        target_view.release();
        wgpuTextureRelease(surface_texture.texture);
    }

    queue.release();
    device.release();
    adapter.release();
    wgpuSurfaceRelease(surface);
    instance.release();

    glfwDestroyWindow(window);
    glfwTerminate();

}
