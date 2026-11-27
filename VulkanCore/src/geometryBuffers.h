#pragma once

#include "Geometry.h"
#include "buffer.h"

namespace Engine {
	const int MAX_INSTANCES = 1024;

	class GeometryBuffers {
	public:
		GeometryBuffers() {};
		~GeometryBuffers() {};

		// Getters
		VkBuffer GetVertexBuffer() { return vertexBuffer; }
		VkDeviceMemory GetVertexBufferMemory() { return vertexBufferMemory; }

		VkBuffer GetInstanceBuffer() { return instanceBuffer; }
		VkDeviceMemory GetInstanceBufferMemory() { return instanceBufferMemory; }

		VkBuffer GetIndexBuffer() { return indexBuffer; }
		VkDeviceMemory GetIndexBufferMemory() { return indexBufferMemory; }

		// Setter
		void LinkGeometry(Geometry* sceneGeom) { geom = sceneGeom; }

		// Destroyers
		void DestroyVkBuffers(VkDevice device);

		// Vertex 
		void createVertexBuffer(VkDevice device, VkCommandPool commandPool, VkPhysicalDevice physicalDevice, VkQueue graphicsQueue);
		// Instance
		void createInstanceBuffer(VkDevice device, VkCommandPool commandPool, VkPhysicalDevice physicalDevice, VkQueue graphicsQueue);
		// InstanceID = -1: update all instances, Param = NA: update entire instanceID
		void updateInstanceBuffer(VkDevice device, int instanceID, InstanceParams param);
		// Index
		void createIndexBuffer(VkDevice device, VkCommandPool commandPool, VkPhysicalDevice physicalDevice, VkQueue graphicsQueue);

	private:
		VkBuffer vertexBuffer;
		VkDeviceMemory vertexBufferMemory;

		VkBuffer instanceBuffer;
		VkDeviceMemory instanceBufferMemory;

		VkBuffer indexBuffer;
		VkDeviceMemory indexBufferMemory;

		Geometry* geom;
	};
}