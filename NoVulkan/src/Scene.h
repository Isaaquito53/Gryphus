#pragma once

#include "Geometry.h"
#include "Camera.h"

// Scene handles things related to CPU scene representation (the geometries, the cam, ...)
// In this version, it also handles instance selection for cubes and connections (lines connecting cubes)

class Scene
{
public:
	// Calls Cube & Line & Camera constructors
	Scene() {};
	~Scene() {};

	// Getters
	Cube* GetCube() { return &m_cube; }
	Line* GetLine() { return &m_line; }
	Bezier* GetBezier() { return &m_bezier; }
	Camera* GetCam() { return &m_cam; }					// Pointer -> ImGui param
	std::vector<int> GetSelection() { return m_selection; }
	bool* GetDrawRays() { return &m_drawRays; }
	float GetRayLength() { return m_rayLength; }
	bool* GetAlign2D() { return &m_align2D; }
	float* GetYAling2D() { return &m_yAlign2D; }

	// Setters
	void SetSelection(std::vector<int> selection) { m_selection = selection; }
	void SetRayLength(float l) { m_rayLength = l; }


	// --- Instance Selection ---
	// Returns the 3d world coord where user clicked at (from view/cam perspective)
	glm::vec3 RayCasting(glm::mat4 projection, glm::mat4 view, int w, int h);
	// Checks if any body/instance has been selected (this function was done for sphere selection, not cube selection).
	// Returns the ID of the selected instance & the type of geometry {id, geomType}
	std::vector<int> SelectionCheck(glm::vec3 ray);
	// Makes the corresponding changes to a body/instance when it is selected
	void MarkBody(std::vector<int> selection);
	// Returns the (prevID, prevGeomType) & (currID, currGeomType) to change its color from gpu.
	std::vector<int> SelectBody(glm::vec3 ray, int w, int h, bool mark);
	// Translates the selected cube to the projected position
	void TranslateCube(glm::vec3 ray, float rayLength);
	// Translates the selected control point of the selected bezier curve to the projected position
	void TranslateBezierControlPoint(glm::vec3 ray, float rayLength, int ctrlPoint);

	//InstanceParams ShowSelectedMenu();

	// Given a custom axis and an angle converts that into the three euler angles
	// This function is from "https://www.euclideanspace.com/maths/geometry/rotations/conversions/angleToEuler/index.htm"
	glm::vec3 ToEulerAngles(glm::vec3 axis, float angle);
	// Push back a new cube
	void PushBackCube(Instance cubeInst, int lineID, ConnectionType connType);
	// Clear cubes instance vector
	void ClearCube();
	// Push back new line
	void PushBackLine(Instance lineInst, int p1, int p2);
	// Clear lines instance vector
	void ClearLine();
	// Updates every bezier curve connected to a cube
	void UpdateConnections(int cubeID);
	// Unattaches a bezier curve from its two attached cubes
	void UnattachBezier(int bezierID);
	// Erases a cube and its connected lines. It also updates the conns of other cubes to delete references to these erased lines.
	void EraseCube(int cubeID);

private:
	Cube m_cube;
	Line m_line;
	Bezier m_bezier;
	Camera m_cam;
	float m_selectionDist = 100.0;
	std::vector<int> m_selection = { -1, GT_NA };
	bool m_drawRays = false;
	float m_rayLength = 5.0;
	bool m_align2D = false;
	float m_yAlign2D = 0.0;
};