#include "renderReport.h"




int gRenderedMeshCount = 0;
int gRenderedTriangleCount = 0;

renderReport::renderReport()
{
	mMeshCount = 0;
	mTriangleCount = 0;
}
	
	
void addReport(renderReport report)
{
	gRenderedMeshCount += report.mMeshCount;
	gRenderedTriangleCount += report.mTriangleCount;
}

void clearReport()
{
	gRenderedMeshCount = 0;
	gRenderedTriangleCount = 0;
}

int getRenderedMeshCount()
{
	return gRenderedMeshCount;
}

int getRenderedTriangleCount()
{
	return gRenderedTriangleCount;
}