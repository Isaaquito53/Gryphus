#pragma once

#include "Scene.h"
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

	class SceneTranslator
	{
	public:
		SceneTranslator();
		~SceneTranslator() {};

		// Getters

		Scene* GetScene() { return m_scene; }
		GeometryBuffers* GetCubeBuffs() { return m_cubeBuffs; }
		GeometryBuffers* GetLineBuffs() { return m_lineBuffs; }
		GeometryBuffers* GetBezierBuffs() { return m_bezierBuffs; }

		// Setup Everything (creates the needed buffers)
		void Setup(VkDevice device, VkCommandPool commandPool, VkPhysicalDevice physicalDevice, VkQueue graphicsQueue);

		// Destroyer
		void Destroy(VkDevice device) { m_cubeBuffs->DestroyVkBuffers(device); m_lineBuffs->DestroyVkBuffers(device); m_bezierBuffs->DestroyVkBuffers(device); }

		void showImGuiOptions(VkDevice device, unsigned int cmdBufferIndex, float engine_time);
		void showImGuiLog();
		void showImGuiConnections();

		void updateCam(float time);

		// Calls any function related with scene input changes (keys+mouse interaction)
		void updateThroughInputs(VkDevice device, UniformBufferObject ubo, int w, int h, float rayLength);
		void connectSelection(VkDevice device, glm::vec3 ray, int w, int h);
		void selectInstance(VkDevice device, glm::vec3 ray, int w, int h);
		void moveSelectedCube(VkDevice device, glm::vec3 ray, float rayLength);
		void moveSelectedBezierControlPoint(VkDevice device, glm::vec3 ray, float rayLength);
		void showCubeMenu(VkDevice device, unsigned int cmdBufferIndex);
		void showLineMenu(VkDevice device, int lineID);
		void showBezierMenu(VkDevice device);

	private:
		void Tree(VkDevice device, int maxDepth);
		void RecursiveTree(std::vector<Instance>& parts, int maxDepth, int depth, Instance parent);

		// Main usage

		Scene* m_scene;
		GeometryBuffers* m_cubeBuffs;
		GeometryBuffers* m_lineBuffs;
		GeometryBuffers* m_bezierBuffs;

		// -- ImGui auxs --

		// - General -

		float m_time = 0.0;

		// - Canopy -

		int m_maxDepth = 0;
		float m_angL = 25;
		float m_angR = -35;

		// - Connections -

		glm::vec3 m_p1;
		glm::vec3 m_p2;
		bool m_cubeLog = true;
		bool m_lineLog = false;
		int m_connectTo = -1;
		int m_lineSelected = -1;
		bool m_showLineMenu = false;
		
		// - Bezier -

		// This is needed because before changing the lod of a bezier we need the current lod to free the instance buffer
		int m_lod = -1;
		int m_selectedCtrlPoint = -1;
	};
}