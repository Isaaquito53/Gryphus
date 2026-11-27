#include "Scene.h"

#include <iostream>

// MODULE

glm::vec3 Scene::RayCasting(glm::mat4 projection, glm::mat4 view, int w, int h)
{
	// 0. 2D Viewport coords
	float xpos = ImGui::GetIO().MousePos.x;
	float ypos = ImGui::GetIO().MousePos.y;
	// 1. 3D Normalised Device coords
	float x = (2.0f * xpos) / w - 1.0f;
	float y = 1.0f - (2.0f * ypos) / h;
	glm::vec3 ray_nds = glm::vec3(x, y, 1.0f);
	// 2. 4D Homogeneous Clip coords
	glm::vec4 ray_clip = glm::vec4(ray_nds.x, ray_nds.y, -1.0f, 1.0f);
	// 3. 4D Eye (Camera) coords
	glm::vec4 ray_eye = glm::inverse(projection) * ray_clip;
	ray_eye = glm::vec4(ray_eye.x, ray_eye.y, -1.0f, 0.0f);
	// 4. 4D World coords
	glm::vec3 ray_world = (glm::inverse(view) * ray_eye);
	ray_world = glm::normalize(ray_world);

	return ray_world;
}

std::vector<int> Scene::SelectionCheck(glm::vec3 ray)
{
	float minDist = m_selectionDist, distBodyCam = 0.0f;
	int minDistBody = -1;
	GeometryType minGeomType = GT_NA;
	// For each body (From 1 to N, because 0 is the skybox)
	for (int i = 0; i < m_cube.GetInstances().size() /* + m_bezier.GetNumCurves()*/; i++)
	{
		glm::vec3 instPos;
		glm::vec3 instDims;
		int id = i;
		GeometryType geomType = GT_CUBE;

		/*
		if (i >= m_cube.GetInstances().size()) {
			geomType = GT_BEZIER;
			id = i - m_cube.GetInstances().size();
			instPos = m_bezier.GetCentroid(id);
			instDims = glm::vec3(glm::distance(instPos, m_bezier.GetControlPoints(id)[0]));
		}
		else if (i < m_cube.GetInstances().size()) {
		*/
		Instance inst = m_cube.GetInstances()[id];
		instPos = inst.translation;
		instDims = inst.scale;
		//}
		
		
		distBodyCam = glm::distance(instPos, m_cam.m_camPos);
		if (distBodyCam < m_selectionDist)
		{
			// Create vector cam<->body
			glm::vec3 camToBody = instPos - m_cam.m_camPos;
			if (m_drawRays) {
				Instance rayLine = { {1.0,1.0,0.0}, m_cam.m_camPos, instPos, {0.0,0.0,0.0} };
				m_line.PushBackElement(rayLine, -1, -1);
			}
			// Ray<->camToBody Dot product
			float dp = glm::dot(camToBody, ray);
			float l = glm::length(ray);
			// Compute scalar projection (length of the camToBody projected on ray)
			float s = dp / l;
			// Compute vector camPos+ray*s (world coords of the projected point)
			glm::vec3 projectedBodyPosition = m_cam.m_camPos + ray * s;
			if (m_drawRays) {
				Instance rayLine = { {0.0,1.0,1.0}, m_cam.m_camPos, projectedBodyPosition, {0.0,0.0,0.0} };
				m_line.PushBackElement(rayLine, -1, -1);
				Instance refLine = { {0.0,0.0,1.0}, instPos, projectedBodyPosition, {0.0,0.0,0.0} };
				m_line.PushBackElement(refLine, -1, -1);
			}
			// Compute the distance between the center of the body and its projection
			float dist = glm::distance(instPos, projectedBodyPosition);
			// Check distance
			// We also check orientation (if the body is where the cam is facing at) because we wouldn't want to select a body behind the cam.
			// This happens because the ray is not a finite vector but a infinite stright line and the orientation matters. This orientation can be checked
			// using the dotproduct because is signed (+: front, -: behind)
			
			if (distBodyCam < minDist && dp >= 0) {
				/*/if (projectedBodyPosition.x <= inst.translation.x + inst.scale.x && projectedBodyPosition.x >= inst.translation.x - inst.scale.x)
				{
					if (projectedBodyPosition.y <= inst.translation.y + inst.scale.y && projectedBodyPosition.y >= inst.translation.y - inst.scale.y)
					{
						if (projectedBodyPosition.z <= inst.translation.z + inst.scale.z && projectedBodyPosition.z >= inst.translation.z - inst.scale.z)
						{
							minDist = distBodyCam;
							minDistBody = i;
						}
					}
				}
			}*/
			
			
				if (dist < (instDims.x + instDims.y + instDims.z) / 3 && distBodyCam < minDist)
				{
					minDist = distBodyCam;
					minDistBody = id;
					minGeomType = geomType;
				}
			}
		}
	}
	if (minDistBody != -1)
		m_rayLength = minDist;
	return { minDistBody, minGeomType };
}


void Scene::MarkBody(std::vector<int> selection)
{
	if (selection[1] == GT_CUBE)
		// If (valid current_instance) then select it
		if (selection[0] != -1)
			m_cube.GetInstance(selection[0]).color = glm::vec3(0.3);
	if (m_selection[1] == GT_CUBE)
		// If (valid previous_instance) then  unselect it
		if (m_selection[0] != -1)
			m_cube.GetInstance(m_selection[0]).color = glm::vec3(1.0);
	/*
	else if (selection[1] == GT_BEZIER) {
		// If (valid current_instance) then select it
		if (selection[0] != -1)
			m_bezier.GetInstance(selection[0]).color = glm::vec3(0.3);
		// If (valid previous_instance) then  unselect it
		if (m_selectedInstance[0] != -1)
			m_bezier.GetInstance(m_selectedInstance[0]).color = glm::vec3(1.0);
	}*/
	m_selection = selection;
	
}

std::vector<int> Scene::SelectBody(glm::vec3 ray, int w, int h, bool mark)
{
	int prevID = -1;
	int currID = -1;
	int prevType = GT_NA;
	int currType = GT_NA;

	std::vector<int> selection = SelectionCheck(ray);

	if (m_drawRays) {
		Instance rayLine = { {1.0,1.0,1.0}, m_cam.m_camPos, m_cam.m_camPos + ray * glm::vec3(5.0), {0.0,0.0,0.0} };
		m_line.PushBackElement(rayLine, -1, -1);
	}

	// If instanceID != m_selectedInstance
	// then we need to change something
	if (selection[0] != m_selection[0] || selection[1] != m_selection[1]) {
		prevID = m_selection[0];
		prevType = m_selection[1];
		currID = selection[0];
		currType = selection[1];
		if (mark) MarkBody(selection);
	}

	return { prevID, prevType, currID, currType };
}

void Scene::TranslateCube(glm::vec3 ray, float rayLength) {
	m_rayLength = rayLength;
	ray *= m_rayLength;
	glm::vec3 projectedBodyPosition;
	if (m_align2D) {
		glm::vec3 planeO = glm::vec3(0.0, m_yAlign2D, 0.0);
		glm::vec3 n = glm::vec3(0.0, 1.0, 0.0);
		float d = glm::dot(planeO - m_cam.m_camPos, n) / glm::dot(ray, n);
		projectedBodyPosition = m_cam.m_camPos + ray*d;
	}
	else
		projectedBodyPosition = m_cam.m_camPos + ray;
	GetCube()->GetInstance(m_selection[0]).translation = projectedBodyPosition;
}

void Scene::TranslateBezierControlPoint(glm::vec3 ray, float rayLength, int ctrlPoint) {
	m_rayLength = rayLength;
	ray *= m_rayLength;
	glm::vec3 projectedBodyPosition;
	if (m_align2D) {
		glm::vec3 planeO = glm::vec3(0.0, m_yAlign2D, 0.0);
		glm::vec3 n = glm::vec3(0.0, 1.0, 0.0);
		float d = glm::dot(planeO - m_cam.m_camPos, n) / glm::dot(ray, n);
		projectedBodyPosition = m_cam.m_camPos + ray * d;
	}
	else
		projectedBodyPosition = m_cam.m_camPos + ray;
	GetBezier()->ChangeControlPoint(m_selection[0], ctrlPoint, projectedBodyPosition);
}

/*
InstanceParams Scene::ShowSelectedMenu() {
	InstanceParams paramChanged = NA;
	// Show sliders,text,... to update values of the selected instance

	ImGui::Text("Instance ID: %d", m_selectedInstance);

	if (ImGui::TreeNode("Transformations")) {
		// Translation:
		glm::vec3 translation = m_cube.GetInstance(m_selectedInstance).translation;
		ImGui::SliderFloat3("Translation", &m_cube.GetInstance(m_selectedInstance).translation[0], -10.0, 10.0);
		if (translation != m_cube.GetInstance(m_selectedInstance).translation)
			paramChanged = TRANSLATION;

		// Scale:
		glm::vec3 scale = m_cube.GetInstance(m_selectedInstance).scale;
		ImGui::SliderFloat3("Scale", &m_cube.GetInstance(m_selectedInstance).scale[0], -10.0, 10.0);
		if (scale != m_cube.GetInstance(m_selectedInstance).scale)
			paramChanged = SCALE;

		// Rotation:
		glm::vec3 rotation = m_cube.GetInstance(m_selectedInstance).rotation;
		ImGui::SliderFloat3("Rotation", &m_cube.GetInstance(m_selectedInstance).rotation[0], -10.0, 10.0);
		if (rotation != m_cube.GetInstance(m_selectedInstance).rotation)
			paramChanged = ROTATION;
		ImGui::TreePop();
	}

	if (ImGui::TreeNode("Connect")) {
		// Create new node (cube)
		glm::vec3 newPos = { float(rand() % 20) - 10,float(rand() % 20) - 10,float(rand() % 20) - 10 };
		Instance newInst = { {1.0,1.0,1.0}, newPos, glm::vec3(1.0,1.0,1.0), {0.0,0.0,0.0} };
		// Add new connection to the current and new cubes.
		// When adding a new connection to a cube that is already in the scene, 
		// instead of doing a push_back we can call Cube.Attach(cubeID, lineID)
		GetCube()->Attach(m_selectedInstance, GetLine()->GetInstances().size());
		GetCube()->PushBackCube(newInst, -1);
		// Add connection (linking these cubes to a new line)
		AddConnection(&GetCube()->GetInstance(m_selectedInstance), &newInst);
		ImGui::TreePop();
	}

	return paramChanged;
}
*/

glm::vec3 Scene::ToEulerAngles(glm::vec3 axis, float angle) {
	double s = sin(angle);
	double c = cos(angle);
	double t = 1 - c;
	glm::vec3 euler;
	if ((axis.x * axis.y * t + axis.z * s) > 0.998) { // north pole singularity detected
		euler.y = 2 * atan2(axis.x * sin(angle / 2), cos(angle / 2));
		euler.z = glm::pi<float>() / 2;
		euler.x = 0;
		//std::cout << "North pole\n";
	}
	else if ((axis.x * axis.y * t + axis.z * s) < -0.998) { // south pole singularity detected
		euler.y = -2 * atan2(axis.x * sin(angle / 2), cos(angle / 2));
		euler.z = -glm::pi<float>() / 2;
		euler.x = 0;
		//std::cout << "South pole\n";
	}
	else {
		euler.y = atan2(axis.y * s - axis.x * axis.z * t, 1 - (axis.y * axis.y + axis.z * axis.z) * t);
		euler.z = asin(axis.x * axis.y * t + axis.z * s);
		euler.x = atan2(axis.x * s - axis.y * axis.z * t, 1 - (axis.x * axis.x + axis.z * axis.z) * t);
	}
	return euler;
}

void Scene::PushBackCube(Instance cubeInst, int bezierID, ConnectionType connType) {
	//if (bezierID != -1)
	m_cube.PushBackElement(cubeInst, bezierID, connType);
}

void Scene::ClearCube() {
	m_cube.ClearElements();
}

void Scene::PushBackLine(Instance lineInst, int p1, int p2) {
	m_line.PushBackElement(lineInst, p1, p2);
}

void Scene::ClearLine() {
	for (int i = 0; i < *m_cube.GetNumInstances(); i++)
		m_cube.ClearConns(i);
	m_line.ClearElements();
}

void Scene::UpdateConnections(int cubeID) {
	int nConns = GetCube()->GetConns(cubeID).size();
	std::vector<int> beziers = GetCube()->GetConns(cubeID);
	std::vector<ConnectionType> connTypes = GetCube()->GetConnTypes(cubeID);
	glm::vec3 cubePos = GetCube()->GetInstance(cubeID).translation;
	for (int i = 0; i < nConns; i++) {
		int bezierID = beziers[i];
		ConnectionType connType = connTypes[i];
		switch (connType)
		{
		case CT_NA:
			break;
		case CT_Start:
			GetBezier()->ChangeControlPoint(bezierID, 0, cubePos);
			break;
		case CT_End:
			GetBezier()->ChangeControlPoint(bezierID, 2, cubePos);
			break;
		default:
			break;
		}
	}
}

void Scene::UnattachBezier(int bezierID) {
	for (int j = 0; j < *GetCube()->GetNumInstances(); j++)
		GetCube()->EraseConn(j, bezierID);
}

void Scene::EraseCube(int cubeID) {
	std::vector<int> linesToErase = GetCube()->GetConns(cubeID);

	int offset = 0;
	// Erase every reference of every line connected to cubeID
	// We use index = 0 because everytime that we delete a reference every index above the erased one decreases by 1.
	for (int i = 0; i < linesToErase.size(); i++) {
		if (GetCube()->GetConns(cubeID)[offset] != -1) {
			int lineToErase = GetCube()->GetConns(cubeID)[offset];
			// To do so, iterate over cubes to find and erase these references
			UnattachBezier(lineToErase);
		}
		else
			offset++;
	}

	// Erase the lines (different for loop because when erasing a line we change the indices)
	for (int i = 0; i < linesToErase.size(); i++) {
		if (linesToErase[i] != -1) {
			GetBezier()->EraseElement(linesToErase[i]);
			// When erasing a line we also move down every index above the erased one, so we should consider this into the linesToErase vector.
			for (int j = 0; j < linesToErase.size(); j++)
				if (linesToErase[j] > linesToErase[i])
					linesToErase[j]--;
		}
	}

	// Erase the cubeID
	GetCube()->EraseElement(cubeID);
}