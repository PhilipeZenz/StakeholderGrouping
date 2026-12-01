#include "../../include/algorithm/ShortestSuccessivePath.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <vector>

const double INF = std::numeric_limits<double>::infinity();

bool ShortestSuccessivePath::run(const AlgorithmInput& input, int* const chosenObjects)
{
    const int numNodes = input.numStakeholders + input.numObjects + 2;

    // Because we need information about the current number of edges for
    // a node while incrementally adding the edges with buildGraph,
    // we use a std::vector here.
    // After the edges have been calculated, we continue with raw pointers
    // what brings a small but measurable performance boost about 5 %.
    std::vector<std::vector<Edge>> edgesVector = std::vector<std::vector<Edge>>(numNodes);
    buildGraph(input, edgesVector);
    Edge** edges = new Edge*[numNodes];
    int* numEdgesPerNode = new int[numNodes];
    for (int i = 0; i < numNodes; ++i)
    {
        numEdgesPerNode[i] = static_cast<int>(edgesVector[i].size());
        edges[i] = edgesVector[i].data();
    }

    double* potentials = new double[numNodes];
    double* distances = new double[numNodes];
    int* parentNodes = new int[numNodes];
    int* parentEdges = new int[numNodes];

    findShortestSuccessivePath(numNodes, edges, numEdgesPerNode, potentials, distances, parentNodes, parentEdges);

    bool result = chooseObjects(input, edges, numEdgesPerNode, chosenObjects);

    delete[] potentials;
    delete[] distances;
    delete[] parentNodes;
    delete[] parentEdges;
    delete[] numEdgesPerNode;
    delete[] edges;

    return result;
}

void ShortestSuccessivePath::buildGraph(
    const AlgorithmInput& input,
    std::vector<std::vector<ShortestSuccessivePath::Edge>>& edgesVector)
{
    int firstObjectNode = firstStakeholderNode + input.numStakeholders;

    auto addEdge = [&edgesVector](int from, int to, double cost) {
        edgesVector[from].push_back({to, 1, 0, cost, (int)edgesVector[to].size()});

        // Reverse edge with negative cost and initial capacity 0.
        // The edge is activated within the algorithm by changing the capacity.
        edgesVector[to].push_back({from, 0, 0, -cost, (int)edgesVector[from].size() - 1});
    };

    for (int stakeholder = 0; stakeholder < input.numStakeholders; ++stakeholder)
    {

        // Edge from source nodes to stakeholder nodes.
        addEdge(sourceNode, stakeholder + firstStakeholderNode, 0);

        // Edges from stakeholders nodes to object nodes
        int numStakeholderObjects = input.getNumInterests(stakeholder);
        for (int idx = 0; idx < numStakeholderObjects; ++idx)
        {
            int stakeholderObject = input.getInterests(stakeholder)[idx];
            double rating = input.getRating(stakeholderObject);
            addEdge(stakeholder + firstStakeholderNode, stakeholderObject + firstObjectNode, -rating);
        }
    }

    // Edges from object nodes to sink
    for (int object = 0; object < input.numObjects; ++object)
    {
        addEdge(object + firstObjectNode, sinkNode, 0);
    }
}

void ShortestSuccessivePath::findShortestSuccessivePath(
    const int numNodes,
    Edge** edges,
    int* numEdgesPerNode,
    double* potentials,
    double* distances,
    int* parentNodes,
    int* parentEdges)
{
    std::fill(potentials, potentials + numNodes, 0.0);

    while (dijkstra(numNodes, edges, numEdgesPerNode, potentials, distances, parentNodes, parentEdges))
    {
        // We found a new shortest path from source to sink.

        // Update potentials
        for (int i = 0; i < numNodes; ++i)
        {
            if (distances[i] != INF)
            {
                potentials[i] += distances[i];
            }
        }

        // Find the bottleneck, which is the the amount of flow that
        // can go through the edge with the smallest remaining capacity.
        int bottleneck = std::numeric_limits<int>::max();
        for (int node = sinkNode; node != sourceNode; node = parentNodes[node])
        {
            int parentNode = parentNodes[node];
            Edge& parentEdge = edges[parentNode][parentEdges[node]];
            bottleneck = std::min(bottleneck, parentEdge.capacity - parentEdge.flow);
        }

        // Increase flow for all edges by the calculated bottleneck value.
        for (int node = sinkNode; node != sourceNode; node = parentNodes[node])
        {
            int parentNode = parentNodes[node];
            Edge& parentEdge = edges[parentNode][parentEdges[node]];

            parentEdge.flow += bottleneck;
            edges[node][parentEdge.reverseEdgeIdx].flow -= bottleneck;
        }
    }
}

bool ShortestSuccessivePath::dijkstra(
    const int numNodes,
    Edge** edges,
    int* numEdgesPerNode,
    double* potentials,
    double* distances,

    int* parentNodes,
    int* parentEdges)
{
    std::fill(distances, distances + numNodes, INF);

    std::priority_queue<
        std::pair<double, int>,
        std::vector<std::pair<double, int>>,
        std::greater<std::pair<double, int>>>
        priorityQueue;

    distances[sourceNode] = 0.0;
    priorityQueue.push({0.0, sourceNode});

    while (!priorityQueue.empty())
    {
        std::pair<double, int> element = priorityQueue.top();
        double distance = element.first;
        int node = element.second;

        priorityQueue.pop();

        if (distance > distances[node])
        {
            continue;
        }

        for (int i = 0; i < numEdgesPerNode[node]; ++i)
        {
            const Edge& edge = edges[node][i];

            if (edge.capacity - edge.flow > 0)
            {
                double reducedCost = edge.cost + potentials[node] - potentials[edge.to];

                if (distances[node] + reducedCost < distances[edge.to] - epsilon)
                {
                    distances[edge.to] = distances[node] + reducedCost;
                    parentNodes[edge.to] = node;
                    parentEdges[edge.to] = i;
                    priorityQueue.push({distances[edge.to], edge.to});
                }
            }
        }
    }

    return distances[sinkNode] != INF;
}

bool ShortestSuccessivePath::chooseObjects(
    const AlgorithmInput& input,
    Edge** edges,
    int* numEdgesPerNode,
    int* const chosenObjects)
{
    int firstObjectNode = firstStakeholderNode + input.numStakeholders;

    for (int stakeholder = 0; stakeholder < input.numStakeholders; ++stakeholder)
    {
        int node = stakeholder + firstStakeholderNode;
        bool found = false;
        for (int i = 0; i < numEdgesPerNode[node]; ++i)
        {
            const Edge& edge = edges[node][i];
            if (edge.flow > 0)
            {
                // Whereever there is a flow through an edge from a
                // stakeholder node to an object node, it means that
                // the stakeholder choses this object.
                chosenObjects[stakeholder] = edge.to - firstObjectNode;
                found = true;
                break;
            }
        }
        if (!found)
        {
            return false;
        }
    }

    return true;
}
