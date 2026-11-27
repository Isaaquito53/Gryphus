#include "geometryBuffers.h"

namespace Engine {
	// ------ GEOMETRYBUFFERS ------
	// Vertex 
	void GeometryBuffers::createVertexBuffer(VkDevice device, VkCommandPool commandPool, VkPhysicalDevice physicalDevice, VkQueue graphicsQueue) {
		VkDeviceSize bufferSize = sizeof(Vertex) * geom->GetVertices().size();

		// Use a local stagingBuffer and copy it to the vertexBuffer
		VkBuffer stagingBuffer;
		VkDeviceMemory stagingBufferMemory;
		createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory, device, physicalDevice);

		// Filling the stagingBuffer
		void* data;
		vkMapMemory(device, stagingBufferMemory, 0, bufferSize, 0, &data);
		memcpy(data, geom->GetVertices().data(), (size_t)bufferSize);
		vkUnmapMemory(device, stagingBufferMemory);

		createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, vertexBuffer, vertexBufferMemory, device, physicalDevice);

		// Copy the local stagingBuffer to the vertexBuffer
		copyBuffer(commandPool, stagingBuffer, vertexBuffer, bufferSize, device, graphicsQueue);

		// Free the local stagingBuffer
		vkDestroyBuffer(device, stagingBuffer, nullptr);
		vkFreeMemory(device, stagingBufferMemory, nullptr);
	}

	// Instance
	void GeometryBuffers::createInstanceBuffer(VkDevice device, VkCommandPool commandPool, VkPhysicalDevice physicalDevice, VkQueue graphicsQueue) {
		VkDeviceSize bufferSize = sizeof(Instance) * MAX_INSTANCES;

		// Use a local stagingBuffer and copy it to the vertexBuffer
		VkBuffer stagingBuffer;
		VkDeviceMemory stagingBufferMemory;
		createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory, device, physicalDevice);

		// Filling the stagingBuffer
		void* data;
		vkMapMemory(device, stagingBufferMemory, 0, bufferSize, 0, &data);
		memcpy(data, geom->GetInstances().data(), (size_t)bufferSize);
		vkUnmapMemory(device, stagingBufferMemory);

		createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
			VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, instanceBuffer, instanceBufferMemory, device, physicalDevice);

		// Copy the local stagingBuffer to the vertexBuffer
		copyBuffer(commandPool, stagingBuffer, instanceBuffer, bufferSize, device, graphicsQueue);

		// Free the local stagingBuffer
		vkDestroyBuffer(device, stagingBuffer, nullptr);
		vkFreeMemory(device, stagingBufferMemory, nullptr);
	}
	void GeometryBuffers::updateInstanceBuffer(VkDevice device, int instanceID, InstanceParams param) {
		// Map the buffer
		void* data;
		vkMapMemory(device, instanceBufferMemory, 0, sizeof(Instance), 0, &data);
		// Copy data to the buffer (change data)
		Instance* gpuData = static_cast<Instance*>(data);
		// Change in GPU
		if (instanceID != -1) {
			if (param != NA) {
				switch (param)
				{
				case 1:
					gpuData[instanceID].color = geom->GetInstances()[instanceID].color; break;
				case 2:
					gpuData[instanceID].translation = geom->GetInstances()[instanceID].translation; break;
				case 3:
					gpuData[instanceID].scale = geom->GetInstances()[instanceID].scale; break;
				case 4:
					gpuData[instanceID].rotation = geom->GetInstances()[instanceID].rotation; break;
				}
			}
			else
				gpuData[instanceID] = geom->GetInstances()[instanceID];
		}
		else
			for (int i = 0; i < geom->GetInstances().size(); i++)
				gpuData[i] = geom->GetInstances()[i];

		// Unmap UniformBufferMemory
		vkUnmapMemory(device, instanceBufferMemory);
	}

	// Index
	void GeometryBuffers::createIndexBuffer(VkDevice device, VkCommandPool commandPool, VkPhysicalDevice physicalDevice, VkQueue graphicsQueue) {
		VkDeviceSize bufferSize = sizeof(uint32_t) * geom->GetIndices().size();

		// Use a local stagingBuffer and copy it to the indexBuffer
		VkBuffer stagingBuffer;
		VkDeviceMemory stagingBufferMemory;
		createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory, device, physicalDevice);

		// Filling the stagingBuffer
		void* data;
		vkMapMemory(device, stagingBufferMemory, 0, bufferSize, 0, &data);
		memcpy(data, geom->GetIndices().data(), (size_t)bufferSize);
		vkUnmapMemory(device, stagingBufferMemory);

		createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, indexBuffer, indexBufferMemory, device, physicalDevice);

		// Copy the local stagingBuffer to the indexBuffer
		copyBuffer(commandPool, stagingBuffer, indexBuffer, bufferSize, device, graphicsQueue);

		// Free the local stagingBuffer
		vkDestroyBuffer(device, stagingBuffer, nullptr);
		vkFreeMemory(device, stagingBufferMemory, nullptr);
	}

	// Destroyer
	void GeometryBuffers::DestroyVkBuffers(VkDevice device) {
		vkDestroyBuffer(device, indexBuffer, nullptr);
		vkFreeMemory(device, indexBufferMemory, nullptr);

		vkDestroyBuffer(device, instanceBuffer, nullptr);
		vkFreeMemory(device, instanceBufferMemory, nullptr);

		vkDestroyBuffer(device, vertexBuffer, nullptr);
		vkFreeMemory(device, vertexBufferMemory, nullptr);
	}
}