//Name: Abdulrahman Hendieh
//LiuID: Abdhe895


#include "costs.h"
#include "trailblazer.h"
#include <algorithm>
// TODO: include any other headers you need; remove this comment
using namespace std;


// Recursively explores unvisited neighbors to reach end, coloring visited nodes GREEN and dead ends GRAY.
bool DfsHelper(BasicGraph& graph, Vertex* current_node, Vertex* end);
// Reconstructs the path from end back to start via previous pointers and reverses it.
void buildPath(vector<Vertex*>& path, Vertex* end);



vector<Node *> depthFirstSearch(BasicGraph& graph, Vertex* start, Vertex* end) {
    graph.resetData();
    vector<Vertex*> path;
    Vertex* current_node = start;

    if (DfsHelper(graph, current_node, end)){
        buildPath(path, end);
    }

    return path;
}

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

vector<Node *> dijkstrasAlgorithm(BasicGraph& graph, Vertex* start, Vertex* end) {
    // TODO: implement this function; remove these comments
    //       (The function body code provided below is just a stub that returns
    //        an empty vector so that the overall project will compile.
    //        You should remove that code and replace it with your implementation.)
    vector<Vertex*> path;
    return path;
}

vector<Node *> aStar(BasicGraph& graph, Vertex* start, Vertex* end) {
    // TODO: implement this function; remove these comments
    //       (The function body code provided below is just a stub that returns
    //        an empty vector so that the overall project will compile.
    //        You should remove that code and replace it with your implementation.)
    vector<Vertex*> path;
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
