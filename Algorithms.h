#pragma once

#include "Graph.h"

MSTResult minimumSpanningTree(const Graph& graph);

PathResult shortestPath(const Graph& graph,
                        int source, int target);
