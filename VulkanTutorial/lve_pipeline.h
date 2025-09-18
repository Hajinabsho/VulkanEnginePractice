#pragma once

#include "lve_device.h"

//std
#include <string>
#include <vector>


namespace lve 
{
	//Setting how different stage in pipeline owrk
	struct PipelineConfigInfo 
	{
		VkPipelineInputAssemblyStateCreateInfo inputAssemblyInfo;



	};



	class LvePipeline {

	public:
		LvePipeline(LveDevice& device, const std::string& vertFilepath, const std::string& fragFilepath, const PipelineConfigInfo& configInfo);
		~LvePipeline() {}

		LvePipeline(const LvePipeline&) = delete;
		void operator=(const LvePipeline&) = delete;

		static PipelineConfigInfo defaultPipelineConfigInfo(uint32_t width, uint32_t height);


	private:
		static std::vector<char> readFile(const std::string& filepath);
		
		void createGraphicsPipeline(
			const std::string& vertFilepath,
			const std::string& fragFilepath,
			const PipelineConfigInfo& configInfo);

		//potentially memory unsafe. If Device is released from memory before the pipeline. But device should always outlive pipeline
		LveDevice& lveDevice; 

		void createShaderModule(const std::vector<char>& code, VkShaderModule* shaderModule);


		VkPipeline graphicsPipeline;
		VkShaderModule vertShaderModule;
		VkShaderModule fragShaderModule;


	};

}
