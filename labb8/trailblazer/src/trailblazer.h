/*
 * TDDD86 Trailblazer
 * This file declares the functions you will write in this assignment.
 *
 * Please do not modify this provided file. Your turned-in files should work
 * with an unmodified version of all provided code files.
 *
 * Author: Marty Stepp
 * Slight modifications by Tommy Farnqvist
 */

#ifndef _trailblazer_h
#define _trailblazer_h

#include <vector>
#include "BasicGraph.h"
// Finds a path from start to end using recursive DFS and reconstructs it via previous pointers.
vector<Node*> depthFirstSearch(BasicGraph& graph, Node* start, Node* end);
// Finds a shortest-step path from start to end using breadth-first search (BFS) and a FIFO queue.
vector<Node*> breadthFirstSearch(BasicGraph& graph, Node* start, Node* end);
// Finds a minimum-cost path from start to end using a priority queue ordered by accumulated cost.
vector<Node*> dijkstrasAlgorithm(BasicGraph& graph, Node* start, Node* end);
// Finds a minimum-cost path from start to end using a priority queue ordered by cost plus heuristic to end.;
vector<Node*> aStar(BasicGraph& graph, Node* start, Node* end);

#endif
