#pragma once

#include "vertex.h"
#include <memory>
#include "ActionLog.h"

enum GeometryType
{
	GT_NA = -1, GT_CUBE = 0, GT_LINE = 1, GT_BEZIER = 2
};

// Parent Geometry Class
class Geometry
{
public:
	Geometry() {};
	~Geometry() {};

	// Getters
	std::vector<Vertex> GetVertices() { return m_vertices; }
	std::vector<uint32_t> GetIndices() { return m_indices; }
	std::vector<Instance> GetInstances() { return m_instances; }
	Instance& GetInstance(int id) { return m_instances[id]; }
	int* GetNumInstances() { return &m_numInstances; }	// Pointer -> ImGui param

	ActionLog* GetActionLog() { return &m_actionLog; }

	// Setters
	void SetVertices(std::vector<Vertex> vertices) { m_vertices = vertices; }
	void SetIndices(std::vector<uint32_t> indices) { m_indices = indices; }
	void SetInstances(std::vector<Instance> instances) {
		m_instances = instances;
		m_numInstances = instances.size();
	}

	// Instance Managing
	void PopBackInstances();
	void PushBackInstances(Instance inst);
	void ClearInstances();
	void FillInstances(std::vector<Instance> instances);
	void EraseInstance(int id);

private:
	std::vector<Vertex> m_vertices;
	std::vector<uint32_t> m_indices;
	std::vector<Instance> m_instances;
	int m_numInstances = 0;

	// Used to have a log of every change that is made in a geometry
	ActionLog m_actionLog;
};

// Cube class (child from Geometry)
class Cube : public Geometry
{
public:
	Cube();
	~Cube() {};

	// Get all the connected lines to cube instanceID
	std::vector<int> GetConns(int instanceID) { return conns[instanceID]; }

	// Adds a new cube
	// If lineID != -1 it means that this cube has a connection (a line attached to it)
	void PushBackElement(Instance inst, int lineID);
	// Attaches 'l' to 'c' (conns['c'].push_back('l')).
	// 'l' is the index of the line, but a value inside conns['c'].
	void Attach(int c, int l);
	// Unattaches 'l' from 'c' (conns['c']['x'] = -1, being 'x' the index where 'l' is at).
	// So c is the index of the cube and l the index of the line (and a value inside the conns[c] vector)
	void Unattach(int c, int l);
	// Erases conns of a cube. 
	// Generally you want to call this function before erasing a cube.
	void EraseConns(int id) { if (id >= 0 && id < conns.size()) conns.erase(conns.begin() + id); }
	// Clear conns of id cube
	void ClearConns(int id) { conns[id].clear(); }
	// Erases a cube and its conns.
	// Before calling this function make sure to erase any line connected to this cube
	void EraseElement(int id) { EraseConns(id); EraseInstance(id); }
	// Clear the instance and conns vectors
	void ClearElements();

private:
	// List of lists of Instances.
	// Inner list: contains all the lineInstanceIDs associated with the cube with instanceID.
	// Outter list: we can have more than one cube instanced, so we want to keep track of every connection for each cube instance.
	std::vector<std::vector<int>> conns;
};

// Line class (child from Geometry)
class Line : public Geometry
{
public:
	Line();
	~Line() {};

	// Get p1 from id
	int GetP1(int id) { return p1s[id]; }

	// Get p2 from id
	int GetP2(int id) { return p2s[id]; }

	// Set p1 from id
	void SetP1(int id, int cubeID) { p1s[id] = cubeID; }

	// Set p2 from id
	void SetP2(int id, int cubeID) { p2s[id] = cubeID; }

	// Adds a new line. 
	void PushBackElement(Instance inst, int cube1, int cube2);
	// Clear the instance and points (p1s&p2s) vectors
	void ClearElements();
	// Erases the content inside p1s[id]
	void EraseP1(int id) { if (id >= 0 && id < p1s.size()) p1s.erase(p1s.begin() + id); }
	// Erases the content inside p2s[id]
	void EraseP2(int id) { if (id >= 0 && id < p2s.size()) p2s.erase(p2s.begin() + id); }
	// Erases a line and its p1&p2
	void EraseElement(int id) { EraseInstance(id); EraseP1(id); EraseP2(id); }

private:
	// A list of Cube instances. For each id returns its p1
	std::vector<int> p1s;
	// A list of Cube instances. For each id returns its p2
	std::vector<int> p2s;
};

class Bezier : public Geometry 
{
public:
	Bezier();
	~Bezier() {};

	// Returns the control points of a bezier curve
	std::vector<glm::vec3> GetControlPoints(int id) { return m_controlPoints[id]; }

	// Returns the lod of a bezier curve
	int GetLod(int id) { return m_lod[id]; }

	// Returns the centroid of a bezier curve
	glm::vec3 GetCentroid(int id);
	// Return num of bezier curves (is not the same as numInstances, because one bezier curve can be formed from more than one line)
	int GetNumCurves() { return m_numCurves; }

	// Used to get the start/end of a line used to draw a bezier curve.
	glm::vec3 CalculateSegmentPoints(float t, std::vector<glm::vec3> controlPoints);
	// Creates all the needed lines to draw a bezier curve with given controlPoints and lod.
	void CreateSegments(std::vector<glm::vec3> controlPoints, int lod);
	// Creates a new bezier curve with controlPoints and lod. Obviously, it also creates the needed lines to draw this curve.
	void PushBackElement(std::vector<glm::vec3> controlPoints, int lod);
	// Frees every line instance that forms a bezier curve
	void FreeBezier(int id);
	// Changes the lod of a bezier
	void ChangeLod(int id, int lod);
	// Changes a control point of a bezier
	void ChangeControlPoint(int id, int cpID, glm::vec3 cpPos);
	// Adds a new control point to a bezier
	void AddControlPoint(int id);

private:
	// One vector of control points for each bezier curve
	std::vector<std::vector<glm::vec3>> m_controlPoints;
	// One lod (level of detail) for each bezier curve
	std::vector<int> m_lod;
	// One vector of starter line ID for each bezier curve.
	// Each bezier curve has m_lod-1 consecutive lines inside instanceBuffer and m_firstLineID is used to keep track of the ID of the first line, thus we have access to the rest of the lines.
	std::vector<int> m_firstLineID;
	// Number of bezier curves (remember that 1 inst of Bezier is not the same as an entire Bezier curve, 
	// one Bezier curve can contain more than one line)
	int m_numCurves = 0;
};