#pragma once

#include <vector>

#include "../base/AlgorithmBase.h"

class ShortestSuccessivePath : public AlgorithmBase
{
  public:
    bool run(const AlgorithmInput& input, int* const chosenObjects) override;
    const char* name() override { return "ShortestSuccessivePath"; }
    AlgorithmEnum algorithmEnum() override { return AlgorithmEnum::SSP; }

  private:
    struct Edge {
        const int to;
        int capacity;
        int flow;
        double cost;
        const int reverseEdgeIdx;
    };
    static constexpr int sourceNode = 0;
    static constexpr int sinkNode = 1;
    static constexpr int firstStakeholderNode = 2;
    void buildGraph(const AlgorithmInput& input, std::vector<std::vector<ShortestSuccessivePath::Edge>>& edgesVector);
    void findShortestSuccessivePath(const int numNodes,
               Edge** edges,
               int* numEdgesPerNode,
               double* potentials,
               double* distances,
               int* parentNodes,
               int* parentEdges);
    bool dijkstra(const int numNodes,
                  Edge** edges,
                  int* numEdgesPerNode,
                  double* potentials,
                  double* distances,
                  int* parentNodes,
                  int* parentEdges);
    bool chooseObjects(const AlgorithmInput& input, Edge** edges, int* numEdgesPerNode, int* const chosenObjects);

    /// <summary>
    /// Epsilon value for double corrections of double imprecision towards zero.
    /// Choosing this value too low may cause the algorithm being stuck in endless
    /// loops, choosing this value too high may lead to inaccurate, suboptimal
    /// solutions yielded by the algorithm.
    /// </summary>
    static constexpr double epsilon = 1e-15;
};
