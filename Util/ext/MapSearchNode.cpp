#include "MapSearchNode.h"
#include "../mathUtil.h"
#include "../vec2.h"
#include "math.h"



MapSearchInterface* gMapSearchInterface = new MapSearchInterface();
bool gUsageMap[256][256];
int gFinalX;
int gFinalY;

MapSearchInterface::MapSearchInterface()
{
	GetMapInterface = NULL;
};

bool MapSearchNode::IsSameState( MapSearchNode &rhs )
{

	// same state in a maze search is simply when (x,y) are the same
	if( (x == rhs.x) &&
		(y == rhs.y) )
	{
		return true;
	}
	else
	{
		return false;
	}

}

void MapSearchNode::PrintNodeInfo()
{
	char str[100];
	sprintf( str, "Node position : (%d,%d)\n", x,y );

	cout << str;
}

// Here's the heuristic function that estimates the distance from a Node
// to the Goal. 

float MapSearchNode::GoalDistanceEstimate( MapSearchNode &nodeGoal, MapSearchNode &nodeStart )
{
	
	float dx = mathUtil::abs(x - nodeGoal.x);
	float dy = mathUtil::abs(y - nodeGoal.y);

	
	//return (dx + dy) - 0.5857864 * mathUtil::getmin(dx, dy);	

	int res = gMapSearchInterface->GetMapInterface( x, y, -1, -1 );
	float heur = (dx + dy) - 0.6 * mathUtil::getmin(dx, dy);	

	if (res == 2)
	{
		heur *= 0.75;
	}
	else if (res == 3)
	{
		heur *= 1.25;
	}
	return heur;


}

bool MapSearchNode::IsGoal( MapSearchNode &nodeGoal )
{

	if( (x == nodeGoal.x) &&
		(y == nodeGoal.y) )
	{
		return true;
	}

	return false;
}

// This generates the successors to the given Node. It uses a helper function called
// AddSuccessor to give the successors to the AStar class. The A* specific initialisation
// is done for each node internally, so here you just set the state information that
// is specific to the application
bool MapSearchNode::GetSuccessors( AStarSearch<MapSearchNode> *astarsearch, MapSearchNode *parent_node )
{

	int parent_x = -1; 
	int parent_y = -1; 

	MapSearchNode NewNode;
	bool nodesAdded = false;

	if( parent_node )
	{
		parent_x = parent_node->x;
		parent_y = parent_node->y;

		if (abs(x - gFinalX) > 1 || abs(y - gFinalY) > 1)
		{
			std::vector<ivec2> npoints;

			if (parent_x == x-1)
			{
				if (parent_y == y)
				{
					npoints.push_back(ivec2(x + 1, y - 1));
					npoints.push_back(ivec2(x + 1, y));
					npoints.push_back(ivec2(x + 1, y + 1));
				}
				else if (parent_y == y-1)
				{
					npoints.push_back(ivec2(x + 1, y - 1));
					npoints.push_back(ivec2(x + 1, y));
					npoints.push_back(ivec2(x + 1, y + 1));
					npoints.push_back(ivec2(x, y + 1));
					npoints.push_back(ivec2(x - 1, y + 1));
				}
				else
				{
					npoints.push_back(ivec2(x + 1, y - 1));
					npoints.push_back(ivec2(x + 1, y));
					npoints.push_back(ivec2(x + 1, y + 1));
					npoints.push_back(ivec2(x, y - 1));
					npoints.push_back(ivec2(x - 1, y - 1));
				}
			}
			else if (parent_x == x+1)
			{
				if (parent_y == y)
				{
					npoints.push_back(ivec2(x - 1, y - 1));
					npoints.push_back(ivec2(x - 1, y));
					npoints.push_back(ivec2(x - 1, y + 1));
				}
				else if (parent_y == y-1)
				{
					npoints.push_back(ivec2(x - 1, y - 1));
					npoints.push_back(ivec2(x - 1, y));
					npoints.push_back(ivec2(x - 1, y + 1));
					npoints.push_back(ivec2(x, y + 1));
					npoints.push_back(ivec2(x + 1, y + 1));
				}
				else
				{
					npoints.push_back(ivec2(x - 1, y - 1));
					npoints.push_back(ivec2(x - 1, y));
					npoints.push_back(ivec2(x - 1, y + 1));
					npoints.push_back(ivec2(x, y - 1));
					npoints.push_back(ivec2(x + 1, y - 1));
				}
			}
			else
			{
				if (parent_y == y-1)
				{
					npoints.push_back(ivec2(x - 1, y + 1));
					npoints.push_back(ivec2(x , y + 1));
					npoints.push_back(ivec2(x + 1, y + 1));
				}
				else
				{
					npoints.push_back(ivec2(x - 1, y - 1));
					npoints.push_back(ivec2(x , y - 1));
					npoints.push_back(ivec2(x + 1, y - 1));	
				}
			}



			for (int i = 0; i < npoints.size(); i ++)
			{
				if (!gUsageMap[npoints[i].x][npoints[i].y])
				{
					if(gMapSearchInterface->GetMapInterface( npoints[i].x, npoints[i].y, x, y ) < 9)
					{
						NewNode = MapSearchNode( npoints[i].x, npoints[i].y );
						astarsearch->AddSuccessor( NewNode );
						gUsageMap[npoints[i].x][npoints[i].y] = true;
					}	
				}
			}
			nodesAdded = true;
		}

		
	}
	if (!nodesAdded)
	{
		// push each possible move except allowing the search to go backwards		
		if (gMapSearchInterface->GetMapInterface( x-1, y, x, y ) < 9) 			
		{
			NewNode = MapSearchNode( x-1, y );
			astarsearch->AddSuccessor( NewNode );
		}	

		if(gMapSearchInterface->GetMapInterface( x, y-1, x, y ) < 9) 
		{
			NewNode = MapSearchNode( x, y-1 );
			astarsearch->AddSuccessor( NewNode );
		}	

		if(gMapSearchInterface->GetMapInterface( x+1, y, x, y ) < 9)
		{
			NewNode = MapSearchNode( x+1, y );
			astarsearch->AddSuccessor( NewNode );
		}	


		if(gMapSearchInterface->GetMapInterface( x, y+1, x, y ) < 9) 
		{
			NewNode = MapSearchNode( x, y+1 );
			astarsearch->AddSuccessor( NewNode );
		}	

		if(gMapSearchInterface->GetMapInterface( x-1, y-1, x, y ) < 9) 
		{
			NewNode = MapSearchNode( x-1, y-1 );
			astarsearch->AddSuccessor( NewNode );
		}	
		if(gMapSearchInterface->GetMapInterface( x-1, y+1, x, y ) < 9) 
		{
			NewNode = MapSearchNode( x-1, y+1 );
			astarsearch->AddSuccessor( NewNode );
		}	
		if(gMapSearchInterface->GetMapInterface( x+1, y-1, x, y ) < 9) 
		{
			NewNode = MapSearchNode( x+1, y-1 );
			astarsearch->AddSuccessor( NewNode );
		}	
		if(gMapSearchInterface->GetMapInterface( x+1, y+1, x, y ) < 9) 
		{
			NewNode = MapSearchNode( x+1, y+1 );
			astarsearch->AddSuccessor( NewNode );
		}
	}

	
	return true;
}

// given this node, what does it cost to move to successor. In the case
// of our map the answer is the map terrain value at this node since that is 
// conceptually where we're moving

float MapSearchNode::GetCost( MapSearchNode &successor )
{

	int res = gMapSearchInterface->GetMapInterface( x, y, successor.x, successor.y );

	if (res ==  1)
	{
		if (x == successor.x || y == successor.y)
		{
			return 1.0f;
		}
		return 1.414213f;
		
	}

	else if (res ==  2)
	{
		if (x == successor.x || y == successor.y)
		{
			return 0.75f;			
		}
		return 1.06065975f;	
	}
	else if (res ==  3)
	{
		if (x == successor.x || y == successor.y)
		{
			return 1.25f;			
		}
		return 1.76776625f;	
	}

	return 9.0f;
}