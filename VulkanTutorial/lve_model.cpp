#include "lve_model.h"

lve::LveModel::LveModel(LveDevice &device, const std::vector<Vertex> &vertices) : lveDevice{device}
{
	createVertexBuffers(vertices);

}

lve::LveModel::~LveModel()
{
	vkDestroyBuffer(lveDevice.device(), vertexBuffer, nullptr);
	vkFreeMemory(lveDevice.device(), vertexBufferMemory, nullptr);

}

void lve::LveModel::bind(VkCommandBuffer commandBuffer)
{
	VkBuffer buffers[] = { vertexBuffer };
	VkDeviceSize offsets[] = { 0 };
	vkCmdBindVertexBuffers(commandBuffer, 0, 1, buffers, offsets);
}

void lve::LveModel::draw(VkCommandBuffer commandBuffer)
{
	vkCmdDraw(commandBuffer, vertexCount, 1, 0, 0);
}

void lve::LveModel::createVertexBuffers(const std::vector<Vertex>& vertices)
{
	vertexCount = static_cast<uint32_t>(vertices.size());
	assert(vertexCount >= 3 && "Vertex count must be at least 3"); // at least one triangle

	VkDeviceSize bufferSize = sizeof(vertices[0]) * vertexCount; //total number of bytes
	lveDevice.createBuffer(
		bufferSize,
		VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
		VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
		vertexBuffer,
		vertexBufferMemory);

	void* data;
	vkMapMemory(lveDevice.device(), vertexBufferMemory, 0, bufferSize, 0, &data);
	memcpy(data, vertices.data(), static_cast<size_t>(bufferSize));
	vkUnmapMemory(lveDevice.device(), vertexBufferMemory);
}

std::vector<VkVertexInputBindingDescription> lve::LveModel::Vertex::getBindingDescriptions()
{
	std::vector<VkVertexInputBindingDescription> bindingDescriptions(1);
	bindingDescriptions[0].binding = 0; //can bind multiple data streams, here we only have one
	bindingDescriptions[0].stride = sizeof(Vertex); //number of bytes from one entry to the next
	bindingDescriptions[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX; //move to next data entry after each vertex

	return bindingDescriptions;

}

std::vector<VkVertexInputAttributeDescription> lve::LveModel::Vertex::getAttributeDescriptions()
{
	std::vector<VkVertexInputAttributeDescription> attributeDescriptions(1);

	//Talking with the vertex shader
	attributeDescriptions[0].binding = 0; //which binding the per-vertex data comes
	attributeDescriptions[0].location = 0; //location directive of the input in the vertex shader	
	attributeDescriptions[0].format = VK_FORMAT_R32G32_SFLOAT; //type of data for attribute, vec2
	attributeDescriptions[0].offset = 0;

	return attributeDescriptions;

}
