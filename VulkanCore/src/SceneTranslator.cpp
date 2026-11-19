#include "SceneTranslator.h"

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

	// ------ SCENETRANSLATOR ------
	SceneTranslator::SceneTranslator() {
		// We initially link our main scene geometry (a cube) to the main GeometryBuffers
		if (m_scene == nullptr) m_scene = new Scene();

		if (m_cubeBuffs == nullptr) m_cubeBuffs = new GeometryBuffers();
		m_cubeBuffs->LinkGeometry(m_scene->GetCube());
		if (m_lineBuffs == nullptr) m_lineBuffs = new GeometryBuffers();
		m_lineBuffs->LinkGeometry(m_scene->GetLine());
		if (m_bezierBuffs == nullptr) m_bezierBuffs = new GeometryBuffers();
		m_bezierBuffs->LinkGeometry(m_scene->GetBezier());
	}

	void SceneTranslator::Setup(VkDevice device, VkCommandPool commandPool, VkPhysicalDevice physicalDevice, VkQueue graphicsQueue) {
		// Cube
		m_cubeBuffs->createVertexBuffer(device, commandPool, physicalDevice, graphicsQueue);
		m_cubeBuffs->createInstanceBuffer(device, commandPool, physicalDevice, graphicsQueue);
		m_cubeBuffs->createIndexBuffer(device, commandPool, physicalDevice, graphicsQueue);
		// Line
		m_lineBuffs->createVertexBuffer(device, commandPool, physicalDevice, graphicsQueue);
		m_lineBuffs->createInstanceBuffer(device, commandPool, physicalDevice, graphicsQueue);
		m_lineBuffs->createIndexBuffer(device, commandPool, physicalDevice, graphicsQueue);
		// Bezier
		m_bezierBuffs->createVertexBuffer(device, commandPool, physicalDevice, graphicsQueue);
		m_bezierBuffs->createInstanceBuffer(device, commandPool, physicalDevice, graphicsQueue);
		m_bezierBuffs->createIndexBuffer(device, commandPool, physicalDevice, graphicsQueue);
	}

	void SceneTranslator::showImGuiOptions(VkDevice device, unsigned int cmdBufferIndex, float engine_time)
	{
		//ImGui::ShowDemoWindow();
		ImGui::Begin("Menu");
		if (ImGui::TreeNode("Cube Instances")) {
			if (ImGui::Button("- Instance")) {
				if (*m_scene->GetCube()->GetNumInstances() > 0) {
					if (m_scene->GetSelection()[0] == *m_scene->GetCube()->GetNumInstances() - 1 && m_scene->GetSelection()[1] == GT_CUBE)
						m_scene->SetSelection({ -1, GT_NA });
					m_scene->EraseConnection(*m_scene->GetCube()->GetNumInstances() - 1);
				}
			}
			if (ImGui::Button("+ Instance")) {
				glm::vec3 newPos = { float(rand() % 20) - 10,float(rand() % 20) - 10,float(rand() % 20) - 10 };
				Instance newInst = { {1.0,1.0,1.0}, newPos, glm::vec3(1.0,1.0,1.0), {0.0,0.0,0.0} };
				m_scene->PushBackCube(newInst, -1);
				m_cubeBuffs->updateInstanceBuffer(device, m_scene->GetCube()->GetInstances().size() - 1, NA);
			}
			if (ImGui::Button("Clear Instances"))
				m_scene->ClearCube();
			if (ImGui::Button("Fill Instances")) {
				std::vector<Instance> insts;
				for (int i = 0; i < MAX_INSTANCES; i++) {
					glm::vec3 newPos = { float(rand() % 20) - 10,float(rand() % 20) - 10,float(rand() % 20) - 10 };
					m_scene->PushBackCube({ {1.0,1.0,1.0}, newPos, glm::vec3(1.0,1.0,1.0), {0.0,0.0,0.0} }, -1);
				}
				//m_scene->GetCube()->FillInstances(insts);
				m_cubeBuffs->updateInstanceBuffer(device, -1, NA);
			}
			ImGui::Text("NumInstances: %.d", m_scene->GetCube()->GetInstances().size());
			ImGui::TreePop();
		}
		if (ImGui::TreeNode("Line Instances")) {
			if (ImGui::Button("Clear Instances"))
				m_scene->ClearLine();
			ImGui::Text("NumInstances: %.d", m_scene->GetLine()->GetInstances().size());
			if (ImGui::Button("Add OG line")) {
				Instance newInst = { {1.0,0.0,0.0}, glm::vec3(0.0,0.0,-0.5), glm::vec3(0.0,0.0,0.5), {0.0,0.0,0.0} };
				m_scene->PushBackLine(newInst, -1, -1);
				m_lineBuffs->updateInstanceBuffer(device, m_scene->GetLine()->GetInstances().size() - 1, NA);
			}
			ImGui::TreePop();
		}
		if (ImGui::TreeNode("Connetions")) {
			ImGui::SliderFloat3("P1", &m_p1.x, -10.0, 10.0);
			ImGui::SliderFloat3("P2", &m_p2.x, -10.0, 10.0);
			if (ImGui::Button("Add connetion")) {
				Instance newInst1 = { {1.0,1.0,1.0}, m_p1, glm::vec3(1.0,1.0,1.0), {0.0,0.0,0.0} };
				Instance newInst2 = { {1.0,1.0,1.0}, m_p2, glm::vec3(1.0,1.0,1.0), {0.0,0.0,0.0} };
				m_scene->PushBackCube(newInst1, m_scene->GetLine()->GetInstances().size());
				m_scene->PushBackCube(newInst2, m_scene->GetLine()->GetInstances().size());
				int numCubes = *m_scene->GetCube()->GetNumInstances();
				m_scene->AddConnection(numCubes - 2, numCubes - 1);
				m_lineBuffs->updateInstanceBuffer(device, -1, NA);
				m_cubeBuffs->updateInstanceBuffer(device, -1, NA);
			}
			ImGui::TreePop();
		}
		if (ImGui::TreeNode("Recursive canopy fractal")) {
			ImGui::SliderInt("Depth", &m_maxDepth, 0, 10);
			ImGui::SliderFloat("AngL", &m_angL, 0, 90);
			ImGui::SliderFloat("AngR", &m_angR, -90, 0);

			if (ImGui::Button("Recursive Tree")) {
				Tree(device, m_maxDepth);
			}
			ImGui::TreePop();
		}
		ImGui::Separator();

		ImGui::Checkbox("SphericalView?", &m_scene->GetCam()->m_spherical);
		ImGui::Text("Cam position: x: %.3f, y: %.3f, z: %.3f", m_scene->GetCam()->m_camPos.x, m_scene->GetCam()->m_camPos.y, m_scene->GetCam()->m_camPos.z);
		ImGui::Text("Cam direction: x: %.3f, y: %.3f, z: %.3f", m_scene->GetCam()->m_camDirection.x, m_scene->GetCam()->m_camDirection.y, m_scene->GetCam()->m_camDirection.z);

		ImGui::Checkbox("DrawRays?", m_scene->GetDrawRays());

		ImGui::Separator();
		ImGui::Text("Total instances: %d", m_scene->GetCube()->GetInstances().size() + m_scene->GetLine()->GetInstances().size());
		if (ImGui::Button("Clear Instances")) {
			if (m_scene->GetSelection()[0] != -1)
				m_scene->SetSelection({ -1, GT_NA });
			m_scene->ClearCube();
			m_scene->ClearLine();
		}

		ImGui::Separator();

		ImGui::Text("FrameRate: %.3f", engine_time - m_time);
		m_time = engine_time;

		ImGui::End();

		//ImGui::ShowDemoWindow();
		/*
		ImGui::Begin("Try different songs");

		if (ImGui::Button("Load song"))
		{
			m_loadShaders = true;
		}

		ImGui::InputText("Loaded song", m_fragmentLoaded, 50);

		if (ImGui::Button("Save song"))
			m_saveShaders = true;

		ImGui::InputText("Saved song", m_fragmentSaved, 50);

		ImGui::Separator();

		std::string sTime = std::to_string(glfwGetTime());
		const char* cTime = sTime.c_str();
		ImGui::Text(cTime);

		ImGui::End();
		*/
		if (ImGui::IsKeyReleased(ImGuiKey_R))
			glfwSetTime(0.0f);
	}

	void SceneTranslator::showImGuiLog() {
		ImGui::Begin("ActionLog");

		ImGuiWindowFlags window_flags = ImGuiWindowFlags_HorizontalScrollbar;

		ImGui::Checkbox("CubeLog?", &m_cubeLog); ImGui::SameLine();
		if (ImGui::Button("Clear CubeLog"))
			m_scene->GetCube()->GetActionLog()->ClearLog();
		if (m_cubeLog) {
			ImGui::BeginChild("CubeLog", ImVec2(ImGui::GetContentRegionAvail().x, 130), ImGuiChildFlags_None, window_flags);
			ActionLog codifiedCubeLogs = *m_scene->GetCube()->GetActionLog();
			int i = codifiedCubeLogs.GetLogs().size() - 25;
			if (i < 0) i = 0;
			for (i; i < codifiedCubeLogs.GetLogs().size(); i++) {
				std::string s = "Cube: " + codifiedCubeLogs.ParseLog(i);
				ImGui::Text(s.c_str());
			}
			ImGui::EndChild();
		}

		ImGui::Separator();

		ImGui::Checkbox("LineLog?", &m_lineLog); ImGui::SameLine();
		if (ImGui::Button("Clear LineLog"))
			m_scene->GetLine()->GetActionLog()->ClearLog();
		if (m_lineLog) {
			ImGui::BeginChild("LineLog", ImVec2(ImGui::GetContentRegionAvail().x, 130), ImGuiChildFlags_None, window_flags);
			ActionLog codifiedLineLogs = *m_scene->GetLine()->GetActionLog();
			for (int i = 0; i < codifiedLineLogs.GetLogs().size(); i++) {
				std::string s = "Line: " + codifiedLineLogs.ParseLog(i);
				ImGui::Text(s.c_str());
			}
			ImGui::EndChild();
		}

		ImGui::End();
	}

	void SceneTranslator::showImGuiConnections() {
		ImGui::Begin("Cube-line relations");
		if (ImGui::BeginTable("Connections", 2)) {
			ImGui::TableSetupColumn("Cube");
			ImGui::TableSetupColumn("Lines connected to");
			ImGui::TableHeadersRow();

			for (int row = 0; row < *m_scene->GetCube()->GetNumInstances(); row++) {
				ImGui::TableNextRow();
				ImGui::TableSetColumnIndex(0);
				ImGui::TextUnformatted(std::to_string(row).c_str());
				ImGui::TableSetColumnIndex(1);
				std::string sConns = "";
				for (int conn = 0; conn < m_scene->GetCube()->GetConns(row).size(); conn++)
					sConns += std::to_string(m_scene->GetCube()->GetConns(row)[conn]) + " ";
				ImGui::TextUnformatted(sConns.c_str());
			}
			ImGui::EndTable();
		}

		if (ImGui::BeginTable("Lines", 3)) {
			ImGui::TableSetupColumn("Line");
			ImGui::TableSetupColumn("P1");
			ImGui::TableSetupColumn("P2");
			ImGui::TableHeadersRow();

			for (int row = 0; row < *m_scene->GetLine()->GetNumInstances(); row++) {
				ImGui::TableNextRow();
				ImGui::TableSetColumnIndex(0);
				ImGui::TextUnformatted(std::to_string(row).c_str());
				int p1 = m_scene->GetLine()->GetP1(row);
				ImGui::TableSetColumnIndex(1);
				ImGui::TextUnformatted(std::to_string(p1).c_str());
				int p2 = m_scene->GetLine()->GetP2(row);
				ImGui::TableSetColumnIndex(2);
				ImGui::TextUnformatted(std::to_string(p2).c_str());

			}
			ImGui::EndTable();
		}
		ImGui::End();
	}

	void SceneTranslator::Tree(VkDevice device, int maxDepth) {
		std::vector<Instance> parts;

		RecursiveTree(parts, maxDepth, 0, { {1.0,1.0,1.0}, glm::vec3(0.0,0.0,0.0), glm::vec3(1.0,1.0,1.0), {0.0,0.0,0.0} });

		m_scene->GetCube()->FillInstances(parts);
		m_cubeBuffs->updateInstanceBuffer(device, -1, NA);
	}

	void SceneTranslator::RecursiveTree(std::vector<Instance>& parts, int maxDepth, int depth, Instance parent) {
		if (maxDepth == depth)
			return;
		else {
			float iSize = maxDepth - depth;
			glm::vec2 posL = glm::vec2(0.0);
			glm::vec2 posR = glm::vec2(0.0);
			float angL = 0.0;
			float angR = 0.0;
			float prevAngL = 0.0;
			float prevAngR = 0.0;

			if (depth != 0) {
				angL = glm::radians(m_angL);
				angR = glm::radians(m_angR);
				posL.x = parent.translation.x;
				posL.y = parent.translation.y;
				posR.x = parent.translation.x;
				posR.y = parent.translation.y;

				prevAngL = parent.rotation.z;
				prevAngR = parent.rotation.z;
				posL = posL + glm::vec2(sin(prevAngL), cos(prevAngL)) * parent.scale.y;
				posL = posL + glm::vec2(sin(angL + prevAngL), cos(angL + prevAngL)) * (iSize / maxDepth * 5);

				posR = posR + glm::vec2(sin(prevAngR), cos(prevAngR)) * parent.scale.y;
				posR = posR + glm::vec2(sin(angR + prevAngR), cos(angR + prevAngR)) * (iSize / maxDepth * 5);

				Instance instR = { {1.0,1.0,1.0}, glm::vec3(posR.x,posR.y,0.0), glm::vec3(iSize / maxDepth,iSize / maxDepth * 5,iSize / maxDepth), {0.0,0.0,angR + prevAngR} };
				parts.push_back(instR);
				RecursiveTree(parts, maxDepth, depth + 1, instR);
			}
			Instance instL = { {1.0,1.0,1.0}, glm::vec3(posL.x,posL.y,0.0), glm::vec3(iSize / maxDepth,iSize / maxDepth * 5,iSize / maxDepth), {0.0,0.0,angL + prevAngL} };
			parts.push_back(instL);
			return RecursiveTree(parts, maxDepth, depth + 1, instL);
		}
	}

	void SceneTranslator::updateCam(float time) {
		m_scene->GetCam()->UpdateCam(time);
	}

	void SceneTranslator::updateThroughInputs(VkDevice device, UniformBufferObject ubo, int w, int h, float rayLength) {
		selectInstance(device, ubo, w, h);
		// If there is anything selected && T is down -> get ray casted
		if (m_scene->GetSelection()[0] != -1 && ImGui::IsKeyDown(ImGuiKey_T)) {
			glm::mat4 fixedProj = ubo.proj;
			fixedProj[1][1] *= -1;
			glm::vec3 ray = m_scene->RayCasting(fixedProj, ubo.view, w, h);
			// If selected is cube -> call TranslateCube && update buffers
			if (m_scene->GetSelection()[1] == GT_CUBE)
				moveSelectedCube(device, ray, rayLength);
			// Else If selected is bezier -> call TranslateBezierControlPoint && update buffers
			else if (m_scene->GetSelection()[1] == GT_BEZIER)
				moveSelectedBezierControlPoint(device, ray, rayLength);
		}
	}

	void SceneTranslator::selectInstance(VkDevice device, UniformBufferObject ubo, int w, int h) {
		std::vector<int> selection = m_scene->SelectBody(ubo.proj, ubo.view, w, h);
		
		// Update prev selected instance color if it is a cube
		if (selection[0] != -1 && selection[1] == GT_CUBE)
			m_cubeBuffs->updateInstanceBuffer(device, selection[0], COLOR);
		// Update curr selected instance color if it is a cube
		if (selection[2] != -1 && selection[3] == GT_CUBE)
			m_cubeBuffs->updateInstanceBuffer(device, selection[2], COLOR);

		// Update line buffer if drawRays is enabled
		if (m_scene->GetDrawRays())
			m_lineBuffs->updateInstanceBuffer(device, -1, NA);
	}

	void SceneTranslator::moveSelectedCube(VkDevice device, glm::vec3 ray, float rayLength) {
		m_scene->TranslateCube(ray, rayLength);
		m_cubeBuffs->updateInstanceBuffer(device, m_scene->GetSelection()[0], TRANSLATION);
		m_scene->UpdateConnection(m_scene->GetSelection()[0]);
		m_lineBuffs->updateInstanceBuffer(device, -1, NA);
	}

	void SceneTranslator::moveSelectedBezierControlPoint(VkDevice device, glm::vec3 ray, float rayLength) {
		if (m_selectedCtrlPoint != -1) {
			m_scene->TranslateBezierControlPoint(ray, rayLength, m_selectedCtrlPoint);
			m_bezierBuffs->updateInstanceBuffer(device, -1, NA);
		}
	}

	void SceneTranslator::showCubeMenu(VkDevice device, unsigned int cmdBufferIndex) {
		std::vector<int> selection = m_scene->GetSelection();
		int selectedID = selection[0];
		int geomType = selection[1];
		if (selectedID != -1 && geomType == GT_CUBE) {
			ImGui::Begin("Cube Instance Editor");
			// Show sliders,text,... to update values of the selected instance

			ImGui::Text("Instance ID: %d", selectedID);

			if (ImGui::TreeNode("Transformations")) {
				// Translation:
				glm::vec3 translation = m_scene->GetCube()->GetInstance(selectedID).translation;
				ImGui::SliderFloat3("Translation", &m_scene->GetCube()->GetInstance(selectedID).translation[0], -10.0, 10.0);
				// If Translation changes:
				// - Update the selected cube in the vkBuffer (only translation).
				// - Update any connection (line) attached to this cube.
				// - Update all teh lines in the vkBuffer.
				if (translation != m_scene->GetCube()->GetInstance(selectedID).translation) {
					m_cubeBuffs->updateInstanceBuffer(device, m_scene->GetSelection()[0], TRANSLATION);
					m_scene->UpdateConnection(selectedID);
					m_lineBuffs->updateInstanceBuffer(device, -1, NA);
				}

				// Scale:
				glm::vec3 scale = m_scene->GetCube()->GetInstance(selectedID).scale;
				ImGui::SliderFloat3("Scale", &m_scene->GetCube()->GetInstance(selectedID).scale[0], -10.0, 10.0);
				// If Scale changes:
				// - Update the selected cube in the vkBuffer (only scale).
				if (scale != m_scene->GetCube()->GetInstance(selectedID).scale)
					m_cubeBuffs->updateInstanceBuffer(device, m_scene->GetSelection()[0], SCALE);

				// Rotation:
				glm::vec3 rotation = m_scene->GetCube()->GetInstance(selectedID).rotation;
				ImGui::SliderFloat3("Rotation", &m_scene->GetCube()->GetInstance(selectedID).rotation[0], -10.0, 10.0);
				// If Rotation changes:
				// - Update the selected cube in the vkBuffer (only rotation).
				if (rotation != m_scene->GetCube()->GetInstance(selectedID).rotation)
					m_cubeBuffs->updateInstanceBuffer(device, m_scene->GetSelection()[0], ROTATION);
				ImGui::TreePop();
			}
			if (ImGui::TreeNode("Connections")) {
				if (m_connectTo >= *m_scene->GetCube()->GetNumInstances())
					m_connectTo = -1;
				ImGui::SliderInt("Connect to", &m_connectTo, -1, *m_scene->GetCube()->GetNumInstances()-1);

				if (ImGui::Button("Connect")) {
					// Connect the selected cube and the other cube to a new line
					m_scene->GetCube()->Attach(selectedID, m_scene->GetLine()->GetInstances().size());
					if (m_connectTo != -1)
						m_scene->GetCube()->Attach(m_connectTo, m_scene->GetLine()->GetInstances().size());
					// Add connection (linking these cubes to a new line)
					m_scene->AddConnection(selectedID, m_connectTo);
					// Update the entire buffer for lines and cubes
					m_lineBuffs->updateInstanceBuffer(device, -1, NA);
					m_cubeBuffs->updateInstanceBuffer(device, -1, NA);
				}

				ImGui::Separator();

				if (ImGui::Button("Random Connection")) {
					// Create new node (cube)
					glm::vec3 newPos = { float(rand() % 20) - 10,float(rand() % 20) - 10,float(rand() % 20) - 10 };
					Instance newInst = { {1.0,1.0,1.0}, newPos, glm::vec3(1.0,1.0,1.0), {0.0,0.0,0.0} };
					// Add new connection to the current and new cubes.
					// When adding a new connection to a cube that is already in the scene, 
					// instead of doing a push_back we can call Cube.Attach(cubeID, lineID)
					m_scene->GetCube()->Attach(selectedID, m_scene->GetLine()->GetInstances().size());
					m_scene->PushBackCube(newInst, m_scene->GetLine()->GetInstances().size());
					// Add connection (linking these cubes to a new line)
					m_scene->AddConnection(selectedID, *m_scene->GetCube()->GetNumInstances() - 1);
					// Update the entire buffer for lines and cubes
					m_lineBuffs->updateInstanceBuffer(device, -1, NA);
					m_cubeBuffs->updateInstanceBuffer(device, -1, NA);
				}

				ImGui::Separator();

				if (m_lineSelected >= m_scene->GetCube()->GetConns(selectedID).size())
					m_lineSelected = -1;
				ImGui::SliderInt("Selected line", &m_lineSelected, 0, m_scene->GetCube()->GetConns(selectedID).size() - 1);

				ImGui::Checkbox("Show Selected Line", &m_showLineMenu);

				if (m_showLineMenu && m_lineSelected != -1)
					showLineMenu(device, m_scene->GetCube()->GetConns(selectedID)[m_lineSelected]);

				ImGui::TreePop();
			}

			if (ImGui::Button("Erase this instance")) {
				m_scene->SetSelection({ -1, GT_NA });
				m_scene->EraseConnection(selectedID);
				m_lineBuffs->updateInstanceBuffer(device, -1, NA);
				m_cubeBuffs->updateInstanceBuffer(device, -1, NA);
			}
			// TODO: Add options to erase this cube and to set a connection to a given cube.
			ImGui::End();
		}
	}

	void SceneTranslator::showLineMenu(VkDevice device, int lineID) {
		if (lineID != -1 && lineID < *m_scene->GetLine()->GetNumInstances()) {
			ImGui::Begin("Line Instance Editor");

			ImGui::Text("Line %d", lineID);

			ImGui::End();
		}
	}

	void SceneTranslator::showBezierMenu(VkDevice device) {
		std::vector<int> selection = m_scene->GetSelection();
		int selectedID = selection[0];
		int geomType = selection[1];
		if (selectedID != -1 && geomType == GT_BEZIER) {
			ImGui::Begin("Bezier Instance Editor");

			ImGui::Text("Bezier %d", selectedID);

			ImGui::Separator();

			m_lod = m_scene->GetBezier()->GetLod(selectedID);
			ImGui::SliderInt("Level of detail", &m_lod, 1, 50);
			if (m_lod != m_scene->GetBezier()->GetLod(selectedID)) {
				m_scene->GetBezier()->ChangeLod(selectedID, m_lod);
				m_bezierBuffs->updateInstanceBuffer(device, -1, NA);
			}

			ImGui::Separator();

			if (ImGui::Button("Add new control point"))
				m_scene->GetBezier()->AddControlPoint(selectedID);

			ImGui::Text("Bezier control points");

			for (int i = 0; i < m_scene->GetBezier()->GetControlPoints(selectedID).size(); i++) {
				ImGui::RadioButton(std::to_string(i).c_str(), &m_selectedCtrlPoint, i);
				ImGui::SameLine();
			}

			ImGui::End();
		}
		else
			m_selectedCtrlPoint = -1;
	}
}