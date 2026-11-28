#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan_raii.hpp>
#include <glfw3.h>
#include "../../logger/logger.hpp"
#include <stdexcept>
#include <cstdlib>
#include <memory>
#include <algorithm>
#include <stdexcept>

namespace heartCore { namespace graphics {
namespace API {

	struct VulkanContext {
	
		std::unique_ptr<vk::raii::Instance> m_instance;
		std::unique_ptr<vk::raii::Context> m_context;

		~VulkanContext();

		bool initVulkan();

		// on failure throw exception
		void initInstance();

	};

} } }