//Name: Abdulrahman Hendieh
//LiuID: Abdhe895


#include "costs.h"
#include "trailblazer.h"
#include <algorithm>
#include<pqueue.h>
#include<queue>
// TODO: include any other headers you need; remove this comment
using namespace std;


// Recursively explores unvisited neighbors to reach end, coloring visited nodes GREEN and dead ends GRAY.
bool DfsHelper(BasicGraph& graph, Vertex* current_node, Vertex* end);
// Reconstructs the path from end back to start via previous pointers and reverses it.
void buildPath(vector<Vertex*>& path, Vertex* end);


// Finds a path from start to end using recursive DFS and reconstructs it via previous pointers.

vector<Node *> depthFirstSearch(BasicGraph& graph, Vertex* start, Vertex* end) {
    graph.resetData();
    vector<Vertex*> path;
    Vertex* current_node = start;

    if (DfsHelper(graph, current_node, end)){
        buildPath(path, end);
    }

    return path;
}
// Finds a shortest-step path from start to end using breadth-first search (BFS) and a FIFO queue.

vector<Node *> breadthFirstSearch(BasicGraph& graph, Vertex* start, Vertex* end) {
    graph.resetData();
    vector<Vertex*> path;
    queue<Vertex*> frontier;
    frontier.push(start);
    start->setColor(YELLOW);
    start->visited = true;
    Vertex* current_node;

    while (!(frontier.empty())){
        current_node = frontier.front();
        frontier.pop();
        current_node->visited = true;
        current_node->setColor(GREEN);

        if (current_node == end){
            end->setColor(GREEN);
            end->visited = true;

            buildPath(path, end);
            return path;
        }

        for (Vertex* next_node: graph.getNeighbors(current_node)){
            if (next_node->visited == true){
                continue;
            }

            next_node->setColor(YELLOW);
            next_node->previous = current_node;
            frontier.push(next_node);
            next_node->visited = true;
        }


    }
    return path;
}


// Finds a minimum-cost path from start to end using a priority queue ordered by accumulated cost.

vector<Node *> dijkstrasAlgorithm(BasicGraph& graph, Vertex* start, Vertex* end) {
    graph.resetData();
    vector<Vertex*> path;

    for (Vertex* node: graph.getNodeSet()){
        node->cost = POSITIVE_INFINITY;
    }

    start->cost = 0.0;
    start->setColor(YELLOW);
    Vertex* current_node;
    PriorityQueue<Vertex*> frontier;
    frontier.enqueue(start, start->cost);


    while (!(frontier.isEmpty())){
        current_node = frontier.dequeue();
        current_node->visited = true;
        current_node->setColor(GREEN);

        if (current_node == end){
            end->setColor(GREEN);
            end->visited = true;

            buildPath(path, end);
            return path;
        }

        for (Edge* edge : graph.getEdgeSet(current_node)){
            Vertex* neighbor_node = edge->finish;

            if (neighbor_node->visited == true){
                continue;
            }

            double new_cost = current_node->cost + edge->cost;

            if (new_cost < neighbor_node->cost){

                if (neighbor_node->cost == POSITIVE_INFINITY){

                    neighbor_node->cost = new_cost;
                    neighbor_node->previous = current_node;
                    neighbor_node->setColor(YELLOW);
                    frontier.enqueue(neighbor_node, new_cost);
                }
                else{
                    neighbor_node->cost = new_cost;
                    neighbor_node->previous = current_node;
                    frontier.changePriority(neighbor_node, new_cost);

                }

            }


        }
    }


    return path;
}
// Finds a minimum-cost path from start to end using a priority queue ordered by cost plus heuristic to end.;

vector<Node *> aStar(BasicGraph& graph, Vertex* start, Vertex* end) {
    graph.resetData();
    vector<Vertex*> path;

    for (Vertex* node: graph.getNodeSet()){
        node->cost = POSITIVE_INFINITY;
    }

    start->cost = 0.0;
    start->setColor(YELLOW);
    Vertex* current_node;
    PriorityQueue<Vertex*> frontier;
    frontier.enqueue(start, start->cost + start->heuristic(end));


    while (!(frontier.isEmpty())){
        current_node = frontier.dequeue();
        current_node->visited = true;
        current_node->setColor(GREEN);

        if (current_node == end){
            end->setColor(GREEN);
            end->visited = true;

            buildPath(path, end);
            return path;
        }

        for (Edge* edge : graph.getEdgeSet(current_node)){
            Vertex* neighbor_node = edge->finish;

            if (neighbor_node->visited == true){
                continue;
            }

            double new_cost = current_node->cost + edge->cost;

            if (new_cost < neighbor_node->cost){

                if (neighbor_node->cost == POSITIVE_INFINITY){

                    neighbor_node->cost = new_cost;
                    neighbor_node->previous = current_node;
                    neighbor_node->setColor(YELLOW);
                    frontier.enqueue(neighbor_node, new_cost + neighbor_node->heuristic(end));
                }
                else{
                    neighbor_node->cost = new_cost;
                    neighbor_node->previous = current_node;
                    frontier.changePriority(neighbor_node, new_cost + neighbor_node->heuristic(end));

                }

            }


        }
    }


    return path;
}



bool DfsHelper(BasicGraph& graph, Vertex* current_node, Vertex* end){

    if (current_node == end){
        end->setColor(GREEN);
        end->visited = true;
        return true;
    }

    current_node->setColor(GREEN);
    current_node->visited = true;
    for (Vertex* next_node: graph.getNeighbors(current_node)){

        if (next_node->visited == true){
            continue;
        }

        next_node->previous = current_node;
        if (DfsHelper(graph, next_node, end)){
            return true;
        }

    }
    current_node->setColor(GRAY);

    return false;
}


void buildPath(vector<Vertex*>& path, Vertex* end){
    Vertex* previous_node = end;
    while (previous_node != nullptr){
        path.push_back(previous_node);
        previous_node = previous_node->previous;
    }
    reverse(path.begin(), path.end());
}
