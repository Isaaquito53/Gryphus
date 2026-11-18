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
	for (int i = 0; i < m_cube.GetInstances().size() + m_bezier.GetNumCurves(); i++)
	{
		glm::vec3 instPos;
		glm::vec3 instDims;
		int id = i;
		GeometryType geomType = GT_CUBE;

		if (i >= m_cube.GetInstances().size()) {
			geomType = GT_BEZIER;
			id = i - m_cube.GetInstances().size();
			instPos = m_bezier.GetCentroid(id);
			instDims = glm::vec3(abs(instPos - m_bezier.GetControlPoints(id)[0]));
		}
		else if (i < m_cube.GetInstances().size()) {
			Instance inst = m_cube.GetInstances()[id];
			instPos = inst.translation;
			instDims = inst.scale;
		}
		
		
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

std::vector<int> Scene::SelectBody(glm::mat4 projection, glm::mat4 view, int w, int h)
{
	int prevID = -1;
	int currID = -1;
	int prevType = GT_NA;
	int currType = GT_NA;

	if (ImGui::IsMouseReleased(1))
	{
		glm::mat4 fixedProj = projection;
		fixedProj[1][1] *= -1;
		glm::vec3 ray = RayCasting(fixedProj, view, w, h);
		std::vector<int> selection = SelectionCheck(ray);
		/* Add line:
		- The line geometry is pointing at z=1. We can imagine that ray is pointing at 0,0,0.
		- To set the position of the new line (instance) is as strightforward as using the camPos and the ray coord
		- To rotate the new line (instance) we should play with euler angles that we use to rotate things in 3d spaces,
			so we use the Xrotation for the "vertical rotation" and Yrotation for the "horizontal rotation"
			(you can check this by selecting an instance on the editor and changing its orientation using the rotation imgui widgets).
			You can imagine that the "vertical rotation" corresponds with the ray.Y  and the "horizontal rotation" with the ray.XZ axis.
			If that is the case, you are wrong with the second supposition. If we could cast every ray from our position we would obtain
			an sphere of projected rays, so we can obtain the "horizontal rotation" only with the opposite coord where the original
			geometry is pointing at (in this case, x because z=1)
		*/
		if (m_drawRays) {
			Instance rayLine = { {1.0,1.0,1.0}, m_cam.m_camPos, m_cam.m_camPos + ray * glm::vec3(5.0), {0.0,0.0,0.0} };
			m_line.PushBackElement(rayLine, -1, -1);
		}
		/*
		glm::vec3 linePos = m_cam.m_camPos + ray * glm::vec3(5.0);
		glm::vec3 ogLine = { 0.0, 0.0, 1.0 };
		glm::vec3 axisRot = glm::normalize(glm::cross(ray, ogLine));
		float axisAng = acos(glm::dot(ray, ogLine));
		glm::vec3 lineAngs = ToEulerAngles(axisRot, axisAng);
		//std::cout << "\nAngs: " << lineAngs.x << "," << lineAngs.y << "," << lineAngs.z << "\n";
		Instance newLine = { {1.0,1.0,1.0}, linePos, glm::vec3(5.0,5.0,5.0), (ray.z / abs(ray.z))  lineAngs};
		m_line.PushBackInstances(newLine);
		*/

		// If instanceID != m_selectedInstance
		// then we need to change something
		if (selection[0] != m_selection[0] || selection[1] != m_selection[1]) {
			prevID = m_selection[0];
			prevType = m_selection[1];
			currID = selection[0];
			currType = selection[1];
			MarkBody(selection);
		}
	}

	return { prevID, prevType, currID, currType };
}



void Scene::TranslateCube(glm::vec3 ray) {
	Instance inst = m_cube.GetInstances()[m_selection[0]];
	glm::vec3 camToBody = glm::vec3(inst.translation) - m_cam.m_camPos;
	glm::vec3 projectedBodyPosition = m_cam.m_camPos + ray * m_rayLength;
	GetCube()->GetInstance(m_selection[0]).translation = projectedBodyPosition;
}

bool Scene::MoveSelectedBody(glm::mat4 projection, glm::mat4 view, int w, int h, float rayLength) {
	m_rayLength = rayLength;
	glm::mat4 fixedProj = projection;
	fixedProj[1][1] *= -1;
	glm::vec3 ray = RayCasting(fixedProj, view, w, h);
	if (ImGui::IsKeyDown(ImGuiKey_T) && m_selection[0] != -1) {
		TranslateCube(ray);
		return true;
	}
	return false;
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

void Scene::PushBackCube(Instance cubeInst, int lineID) {
	m_cube.PushBackElement(cubeInst, lineID);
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

void Scene::AddConnection(int c1, int c2) {
	Instance cube1 = {}, cube2 = {};
	glm::vec3 p1 = { 0.0f, 0.0f, -0.5f }, p2 = { 0.0f, 0.0f, 0.5f };

	if (c1 != -1) {
		cube1 = m_cube.GetInstance(c1);
		p1 = cube1.translation;
	}
	if (c2 != -1) {
		cube2 = m_cube.GetInstance(c2);
		p2 = cube2.translation;
	}
	
	Instance newLine = { {1.0,1.0,1.0}, p1, p2, {0.0,0.0,0.0} };
	m_line.PushBackElement(newLine, c1, c2);
	
	/*
	// pos
	glm::vec3 c = { (p1.x + p2.x) / 2 , (p1.y + p2.y) / 2 , (p1.z + p2.z) / 2 };
	// scale
	float dist = glm::distance(p1, p2);
	// rotation
	glm::vec3 dir = glm::normalize(p1-c);
	glm::vec3 ogLine = { 0.0, 0.0, 1.0 };
	glm::vec3 axisRot = glm::normalize(glm::cross(dir, ogLine));
	float axisAng = acos(glm::dot(dir, ogLine));
	glm::vec3 lineAngs = ToEulerAngles(axisRot, axisAng);
	// Same problem of ray: when z=0 or near 0 strange stuff happens
	
	std::cout << "\nP1:" << p1.x << "," << p1.y << "\n";
	std::cout << "P2:" << p2.x << "," << p2.y << "\n";
	std::cout << "Center:" << c.x << "," << c.y << "\n";
	std::cout << "Dir:" << dir.x << "," << dir.y << "\n";
	std::cout << "Ang:" << lineAngs.y << "," << lineAngs.x << "\n";
	
	Instance newLine = { {1.0,0.0,1.0}, c, glm::vec3(dist,dist,dist), lineAngs };
	m_line.PushBackInstances(newLine);
	*/
}

void Scene::UpdateConnection(int cubeID) {
	std::vector<int> conns = m_cube.GetConns(cubeID);
	// For each connection attached to this point update its p1 or p2
	for (int i = 0; i < conns.size(); i++) {
		if (conns[i] != -1) {
			int p1 = m_line.GetP1(conns[i]);
			int p2 = m_line.GetP2(conns[i]);
			if (cubeID == p1)
				m_line.GetInstance(conns[i]).p1 = m_cube.GetInstance(cubeID).translation;
			else if (cubeID == p2)
				m_line.GetInstance(conns[i]).p2 = m_cube.GetInstance(cubeID).translation;
		}
	}
}

void Scene::EraseConnection(int cubeID) {
	std::vector<int> connsToErase = m_cube.GetConns(cubeID);
	// Erase all lines connected to this cube (problem: when erasing a line the vector size changes)
	int p = 0;
	for (int i = 0; i < connsToErase.size(); i++) {
		// Is valid conn?
		if (connsToErase[i] != -1) {
			int p1 = m_line.GetP1(connsToErase[i]+p);
			int p2 = m_line.GetP2(connsToErase[i]+p);
			if (cubeID != p1)
				m_cube.Unattach(p1, connsToErase[i]);
			else if (cubeID != p2)
				m_cube.Unattach(p2, connsToErase[i]);
			m_line.EraseElement(connsToErase[i]+p);
			p--;
		}
	}
	// Erase cube
	m_cube.EraseElement(cubeID);
	// Change connections names to match indexes
	// for all cubes
	//		cs[cID].conns.clear()
	//		for all cubes
	//			if (cID < pointID && cID == p1|p2) {cs[cID].conns = lID}
	//			else if (cID + 1 == p1|p2) {ls[lID].p1|p2 = cID, cs[cID].conns = lID}
	for (int c = 0; c < *m_cube.GetNumInstances(); c++) {
		m_cube.ClearConns(c);
		for (int l = 0; l < *m_line.GetNumInstances(); l++) {
			int p1 = m_line.GetP1(l);
			int p2 = m_line.GetP2(l);
			if (c < cubeID) {
				if (c == p1 || c == p2) m_cube.Attach(c, l);
			}
			else {
				if (c + 1 == p1) {
					m_line.SetP1(l, c);
					m_cube.Attach(c, l);
				}
				else if (c + 1 == p2) {
					m_line.SetP2(l, c);
					m_cube.Attach(c, l);
				}
			}
		}
	}
	/*
	for (int i = 0; i < *GetLine()->GetNumInstances(); i++) {
		std::vector<int> connsToChange = GetCube()->GetConns(i);
		for (int j = 0; j < connsToChange.size(); j++) {
			if (j != -1) {
				int p1 = GetLine()->GetP1(connsToChange[j]);
				int p2 = GetLine()->GetP2(connsToChange[j]);
				if (p1 == i + 1) {
					GetLine()->SetP1(connsToChange[j], i);
					GetLine()->GetInstance(connsToChange[j]).p1 = GetCube()->GetInstance(i).translation;
				}
				else if (p2 == i + 1) {
					GetLine()->SetP2(connsToChange[j], i);
					GetLine()->GetInstance(connsToChange[j]).p2 = GetCube()->GetInstance(i).translation;
				}
			}
		}
	}
	*/
}

void Scene::EraseConnectionLine(int lineID) {
	int p1 = GetLine()->GetP1(lineID);
	if (p1 != -1)
		GetCube()->Unattach(p1, lineID);
	int p2 = GetLine()->GetP2(lineID);
	if (p2 != -1)
		GetCube()->Unattach(p2, lineID);
	GetLine()->EraseElement(lineID);
}