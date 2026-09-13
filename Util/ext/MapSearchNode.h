#pragma once

#include "stlastar.h"



typedef int (*GetMapMethod)(int, int, int, int) ;


class MapSearchInterface
{
public:

	MapSearchInterface();

	GetMapMethod GetMapInterface;


};


class MapSearchNode
{
public:
	int x;	 // the (x,y) positions of the node
	int y;	

	MapSearchNode() { x = y = 0; }
	MapSearchNode( int px, int py ) { x=px; y=py; }

	float GoalDistanceEstimate( MapSearchNode &nodeGoal, MapSearchNode &nodeStart);
	bool IsGoal( MapSearchNode &nodeGoal );
	bool GetSuccessors( AStarSearch<MapSearchNode> *astarsearch, MapSearchNode *parent_node );
	float GetCost( MapSearchNode &successor );
	bool IsSameState( MapSearchNode &rhs );

	void PrintNodeInfo(); 



};