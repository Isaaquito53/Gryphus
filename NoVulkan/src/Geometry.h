#pragma once

#include "vertex.h"
#include <memory>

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

	// Setters
	void SetVertices(std::vector<Vertex> vertices) { m_vertices = vertices; }
	void SetIndices(std::vector<uint32_t> indices) { m_indices = indices; }
	void SetInstances(std::vector<Instance> instances) {
		m_instances = instances;
		m_numInstances = instances.size();
	}

	// Instance Managing
	void PopBackInstances() { if (!m_instances.empty()) { m_instances.pop_back(); m_numInstances--; } }
	void PushBackInstances(Instance inst) { m_instances.push_back(inst); m_numInstances++; }
	void ClearInstances() { m_instances.clear(); m_numInstances = 0; }
	void FillInstances(std::vector<Instance> instances) { m_instances = instances; }
	void EraseInstance(int id) { if (id >= 0 && id < m_numInstances) { m_instances.erase(m_instances.begin() + id); m_numInstances--; } }

private:
	std::vector<Vertex> m_vertices;
	std::vector<uint32_t> m_indices;
	std::vector<Instance> m_instances;
	int m_numInstances = 0;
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