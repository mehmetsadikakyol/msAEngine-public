#include "AStarHelper.h"


extern MapSearchInterface* gMapSearchInterface;
extern bool gUsageMap[256][256];
extern int gFinalX;
extern int gFinalY;


std::vector<ivec2> AStarHelper::calculateRoad(ivec2 start, ivec2 end, GetMapMethod mapMethod, int mapLen, bool *success)
{

	gFinalX = end.x;
	gFinalY = end.y;

	for (int x = 0; x < mapLen; x ++)
		for (int y = 0; y < mapLen; y ++)
		{
			gUsageMap[x][y] = false;
		}
	
	AStarSearch<MapSearchNode> astarsearch;

	gMapSearchInterface->GetMapInterface = mapMethod;

	std::vector<ivec2> result;

	// Create a start state
	MapSearchNode nodeStart;
	nodeStart.x = start.x;
	nodeStart.y = start.y; 

	// Define the goal state
	MapSearchNode nodeEnd;
	nodeEnd.x = end.x;						
	nodeEnd.y = end.y; 

	// Set Start and goal states


	astarsearch.SetStartAndGoalStates( nodeStart, nodeEnd );

	unsigned int SearchState;
	unsigned int SearchSteps = 0;

	do
	{
		SearchState = astarsearch.SearchStep();

		SearchSteps++;
	}
	while( SearchState == AStarSearch<MapSearchNode>::SEARCH_STATE_SEARCHING );

	if( SearchState == AStarSearch<MapSearchNode>::SEARCH_STATE_SUCCEEDED )
	{
		MapSearchNode *node = astarsearch.GetSolutionStart();

		int steps = 0;

		ivec2 snode;
		snode.set(node->x, node->y);
		result.push_back(snode);

		for( ;; )
		{
			node = astarsearch.GetSolutionNext();

			if( !node )
			{
				break;
			}

			ivec2 inode;
			inode.set(node->x, node->y);
			result.push_back(inode);

			steps ++;

		};

		astarsearch.FreeSolutionNodes();

		*success = true;

	}
	else if( SearchState == AStarSearch<MapSearchNode>::SEARCH_STATE_FAILED ) 
	{		
		*success = false;
	}

	
	astarsearch.EnsureMemoryFreed();

	return result;
}
