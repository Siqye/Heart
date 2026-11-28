#include "vulkancontext.hpp"

namespace heartCore { namespace graphics {		
namespace API {

    void VulkanContext::initInstance() {
        constexpr vk::ApplicationInfo appInfo{ .pApplicationName = "Hello Triangle",
                                      .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
                                      .pEngineName = "No Engine",
                                      .engineVersion = VK_MAKE_VERSION(1, 0, 0),
                                      .apiVersion = vk::ApiVersion14 };

		// Get the required instance extensions from GLFW.
		uint32_t glfwExtensionCount = 0;
		auto     glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

		// Check if the required GLFW extensions are supported by the Vulkan implementation.
		auto extensionProperties = m_context->enumerateInstanceExtensionProperties();
		for (uint32_t i = 0; i < glfwExtensionCount; ++i) {
			if (std::ranges::none_of(extensionProperties,
				[glfwExtension = glfwExtensions[i]](auto const& extensionProperty) { return strcmp(extensionProperty.extensionName, glfwExtension) == 0; }))
			{
				throw std::runtime_error("Required GLFW extension not supported: " + std::string(glfwExtensions[i]));
			}
		}

		vk::InstanceCreateInfo createInfo {
			.pApplicationInfo = &appInfo,
			.enabledExtensionCount = glfwExtensionCount,
			.ppEnabledExtensionNames = glfwExtensions };


		m_instance = std::make_unique<vk::raii::Instance>(m_context, createInfo);
    }

    bool VulkanContext::initVulkan() {
		try {
			initInstance();
		} catch (const vk::SystemError& err) {
			std::string msg = std::to_string("Vulkan error: " + err.what());
			LOG_FATAL(msg);
			return false;
		} catch (std::exception ex) {
			std::string msg = std::to_string("Error: " + ex.what());
			LOG_FATAL(msg);
			return false;
		}
		
		return true;
    }

    VulkanContext::~VulkanContext() {}

} } }