#pragma once

class renderReport 
{

public:
	renderReport();

	int mMeshCount;
	int mTriangleCount;

};


void addReport(renderReport report);

void clearReport();

int getRenderedMeshCount();

int getRenderedTriangleCount();