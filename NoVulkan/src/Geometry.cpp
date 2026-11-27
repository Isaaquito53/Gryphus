#include "Geometry.h"

void Geometry::PopBackInstances() { 
	if (!m_instances.empty()) { 
		m_instances.pop_back(); 
		m_numInstances--; 
		m_actionLog.PushLog({ AC_Erase, m_numInstances });
	} 
}

void Geometry::PushBackInstances(Instance inst) { 
	m_instances.push_back(inst); 
	m_numInstances++; 
	m_actionLog.PushLog({ AC_Add, m_numInstances - 1 });
}

void Geometry::ClearInstances() { 
	m_instances.clear(); 
	m_numInstances = 0; 
	m_actionLog.PushLog({ AC_Clear });
}

void Geometry::FillInstances(std::vector<Instance> instances) { 
	m_instances = instances; 
	m_actionLog.PushLog({ AC_Fill });
}

void Geometry::EraseInstance(int id) { 
	if (id >= 0 && id < m_numInstances) { 
		m_instances.erase(m_instances.begin() + id); 
		m_numInstances--;
		m_actionLog.PushLog({ AC_Erase, id });
	} 
}

Cube::Cube() {
	SetVertices({
			{{-1.0f, -1.0f, 1.0f}, {0.25f, 0.25f, 0.25f}, {0.0f, 0.0f}},
			{{1.0f, -1.0f, 1.0f}, {0.5f, 0.5f, 0.5f}, {1.0f, 0.0f}},
			{{1.0f, 1.0f, 1.0f}, {0.75f, 0.75f, 0.75f}, {1.0f, 1.0f}},
			{{-1.0f, 1.0f, 1.0f}, {1.0f, 1.0f, 1.0f}, {0.0f, 1.0f}},
			{{1.0f, 1.0f, -1.0f}, {0.75f, 0.75f, 0.75f}, {1.0f, 1.0f}},
			{{1.0f, -1.0f, -1.0f}, {0.5f, 0.5f, 0.5f}, {1.0f, 0.0f}},
			{{-1.0f, -1.0f, -1.0f}, {0.25f, 0.25f, 0.25f}, {0.0f, 0.0f}},
			{{-1.0f, 1.0f, -1.0f}, {1.0f, 1.0f, 1.0f}, {0.0f, 1.0f}},
		});
	PushBackElement({ {1.0, 1.0, 1.0}, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), {0.0f, 0.0f, 0.0f} }, -1, CT_NA);
	SetIndices({
			0, 1, 2, 2, 3, 0,
			4, 5, 6, 6, 7, 4,
			1, 5, 2, 5, 4, 2,
			6, 0, 7, 0, 3, 7,
			2, 4, 3, 4, 7, 3,
			6, 5, 0, 5, 1, 0
		});
}

void Cube::PushBackElement(Instance inst, int bezierID, ConnectionType connType) {
	PushBackInstances(inst);
	m_connBezier.push_back({ {bezierID} });
	m_connType.push_back({ connType });
	if (bezierID != -1)
		GetActionLog()->PushLog({ AC_Attach, *GetNumInstances() - 1, bezierID });
}

void Cube::Attach(int cubeID, int bezierID, ConnectionType connType) {
	m_connBezier[cubeID].push_back(bezierID);
	m_connType[cubeID].push_back(connType);
	if (bezierID != -1)
		GetActionLog()->PushLog({AC_Attach, cubeID, bezierID });
}

void Cube::Unattach(int c, int l) {
	if (c != -1) {
		if (m_connBezier[c].size() >= 0) {
			for (int i = 0; i < m_connBezier[c].size(); i++) {
				if (m_connBezier[c][i] == l)
					m_connBezier[c].erase(m_connBezier[c].begin() + i);
			}
		}
		else
			m_connBezier[c][0] = -1;
		GetActionLog()->PushLog({ AC_Unattach, c, l });
	}
}

void Cube::ClearElements() {
	ClearInstances();
	m_connBezier.clear();
	m_connType.clear();
}

void Cube::EraseConns(int id) {
	if (id >= 0 && id < m_connBezier.size() && id < m_connType.size()) {
		m_connBezier.erase(m_connBezier.begin() + id);
		m_connType.erase(m_connType.begin() + id);
	}
}

void Cube::EraseConn(int id, int connID) {
	for (int i = 0; i < m_connBezier[id].size(); i++) {
		if (m_connBezier[id][i] == connID) {
			m_connBezier[id].erase(m_connBezier[id].begin() + i);
			m_connType[id].erase(m_connType[id].begin() + i);
		}
		if (i < m_connBezier[id].size() && m_connBezier[id][i] > connID)
			m_connBezier[id][i]--;
	}
}

Line::Line() {
	SetVertices({
			{{0.0f, 0.0f, -0.5f}, {1.0f, 1.0f, 1.0f}, {0.0f, 0.0f}},
			{{0.0f, 0.0f, 0.5f}, {1.0f, 1.0f, 1.0f}, {1.0f, 0.0f}}
		});
	PushBackElement({ {1.0, 1.0, 1.0}, glm::vec3(0.0f, 0.0f, -0.5f), glm::vec3(0.0f, 0.0f, 0.5f), {0.0f, 0.0f, 0.0f} }, -1, -1);
	SetIndices({
			0, 1
		});
}

void Line::PushBackElement(Instance inst, int cube1, int cube2) {
	PushBackInstances(inst);
	if (cube1 != -1 && cube2 != -1)
		GetActionLog()->PushLog({ AC_Conn, *GetNumInstances() - 1, cube1, cube2 });
}

void Line::ClearElements() {
	ClearInstances();
}

Bezier::Bezier() {
	SetVertices({
			{{0.0f, 0.0f, -0.5f}, {1.0f, 1.0f, 1.0f}, {0.0f, 0.0f}},
			{{0.0f, 0.0f, 0.5f}, {1.0f, 1.0f, 1.0f}, {1.0f, 0.0f}}
		});
	PushBackElement({ glm::vec3(0.0f, 0.0f, -0.5f), glm::vec3(1.0f, 0.0f, -0.2f), glm::vec3(0.0f, 0.0f, 0.5f) }, 15);
	SetIndices({
			0, 1
		});
}

glm::vec3 Bezier::GetCentroid(int id) {
	/*
	glm::vec3 c = glm::vec3(0.0);
	float n = m_controlPoints[id].size();
	for (int i = 0; i < int(n); i++)
		c += m_controlPoints[id][i];
	return c / n;
	*/
	float n = m_controlPoints[id].size();
	glm::vec3 d = m_controlPoints[id][n - 1] - m_controlPoints[id][0];
	return m_controlPoints[id][0] + d / float(2.0);
}

glm::vec3 Bezier::CalculateSegmentPoints(float t, std::vector<glm::vec3> controlPoints) {
	glm::vec3 p = glm::vec3(0.0);
	int n = controlPoints.size()-1;
	for (int i = 0; i <= n; i++)
		p += controlPoints[i] * float(pow(1 - t, n - i)) * float(pow(t, i));
	return p;
}

void Bezier::CreateSegments(std::vector<glm::vec3> controlPoints, int lod) {
	// Get segment points (start/end of every segment used to draw the bezier curve with lod)
	float step = 1.0 / lod;
	float t;
	std::vector<glm::vec3> segmentPoints;
	for (int i = 0; i <= lod; i++) {
		t = step * i;
		segmentPoints.push_back(CalculateSegmentPoints(t, controlPoints));
	}
	// Create lines
	for (int l = 0; l < lod; l++) {
		Instance line = { { 1.0, 1.0, 1.0 }, segmentPoints[l], segmentPoints[l + 1], {0.0f, 0.0f, 0.0f} };
		PushBackInstances(line);
	}
}

void Bezier::PushBackElement(std::vector<glm::vec3> controlPoints, int lod) {
	m_controlPoints.push_back(controlPoints);
	m_lod.push_back(lod);

	// Keep track of the first line ID
	m_firstLineID.push_back(*GetNumInstances());

	CreateSegments(controlPoints, lod);

	m_numCurves++;
}

void Bezier::ClearElements() {
	ClearInstances();
	m_numCurves = 0;
	m_controlPoints.clear();
	m_firstLineID.clear();
	m_lod.clear();
}

void Bezier::FreeBezier(int id) {
	int offset = m_firstLineID[id];
	for (int l = 0; l < m_lod[id]; l++)
		EraseInstance(offset);
	// once you clean the lines of the bezier you want to delete, you should update every firstLineID below
	offset = 0;
	for (int nextID = 0; nextID < m_numCurves; nextID++) 
		if (m_firstLineID[nextID] > m_firstLineID[id])
			m_firstLineID[nextID] -= m_lod[id];
}

void Bezier::UpdateFirstLineID(int id) {
	if (id != 0)
		m_firstLineID[id] = m_firstLineID[id - 1] + m_lod[id - 1];
	else
		m_firstLineID[id] = 0;
}

void Bezier::ChangeLod(int id, int lod) {
	FreeBezier(id);
	m_lod[id] = lod;
	m_firstLineID[id] = *GetNumInstances();
	CreateSegments(m_controlPoints[id], lod);
}

void Bezier::ChangeControlPoint(int id, int cpID, glm::vec3 cpPos) {
	FreeBezier(id);
	m_controlPoints[id][cpID] = cpPos;
	m_firstLineID[id] = *GetNumInstances();
	CreateSegments(m_controlPoints[id], m_lod[id]);
}

void Bezier::AddControlPoint(int id) {
	FreeBezier(id);
	glm::vec3 lastCP = m_controlPoints[id][m_controlPoints[id].size() - 1];
	m_controlPoints[id].push_back(lastCP);
	m_firstLineID[id] = *GetNumInstances();
	CreateSegments(m_controlPoints[id], m_lod[id]);
}

void Bezier::EraseElement(int id) {
	FreeBezier(id);
	m_controlPoints.erase(m_controlPoints.begin() + id);
	m_firstLineID.erase(m_firstLineID.begin() + id);
	m_lod.erase(m_lod.begin() + id);
	m_numCurves--;
}