# Shortest Successive Path (reference implementation)

The Stakeholder Object Assignment Problem can be solved with an adaption of the
Shortest Successive Path algorithm. The Shortest Successive Path algorithm
operates on a graph $G = (V, E)$ with vertices $V$ and edges $E$, where each
edge $e \in E$ is assigned:

 * a capacity $cap(e)$
 * a cost $cost(e)$
 
The Shortest Successive Path Algorithm finds the cheapest ways through the graph
how the greatest amount of flow can be moved from the source to the sink.

See also: https://cp-algorithms.com/graph/min_cost_flow.html

## Adaption

To adapt the Shortest Successive Path algorithm to the Stakeholder Object
Assignment Problem with

 * the objects $\mathbb{O}$, 
 * the stakeholders $\mathbb{S}$, 
 * the ratings $r(o)$ and 
 * the interests $I(s)$

a graph is modelled where, 

 * each stakeholder $s \in \mathbb{S}$ is represented by a vertex $v(s)$ and 
 * each object $o \in \mathbb{O}$ is represented by a vertex $v(o)$. 
  
 Therefore, together with the source $v_{source}$ and sink $v_{sink}$, the total
number of vertices is:

$$\vert V \vert = \vert \mathbb{O} \vert + \vert \mathbb{S} \vert + 2$$

The edges are created in the following way:

1. There is an edge from the source to each stakeholder with the cost $0$, i.e.,
we allow all stakeholders to choose without negative impact to the total cost.

$$ \forall s \in \mathbb{S}: \exists e \in E: e = (v_{source}, v(s)), \quad
   cost(e) = 0 $$

2. From a stakeholder node, there is an edge to each object of interest of this
   stakeholder, with the negative object rating assigned as cost. The rating has
   to be inverted because Shortest Successive Path minimizes the cost while we
   want to maximize the rating.

$$ \forall s \in \mathbb{S}: \forall o \in I(s): E: e = (v(s), v(o)), \quad
   cost(e) = -r(o) $$

3. From each object node, there is an edge to the sink with cost 0. The rating
   has already been considered in the edges from the stakeholders to the
   objects, so no need to differentiate between the edges here.

$$ \forall o \in \mathbb{O}: \exists e \in E: e = (v(o), v_{sink}), \quad
   cost(e) = 0 $$

Therefore, the total number of edges is:

$$ \vert E \vert = \vert \mathbb{O} \vert + \vert \mathbb{S} \vert + \sum_{x =
1}^{\vert \mathbb{S} \vert}{\vert I(s_x) \vert} $$

Because we want each stakeholder to choose exactly one object and there shall be
now way how a stakeholder can split his choice among different objects, the
capacity of all edges in the graph is $1$.

$$\forall e \in E: cap(e) = 1$$


The capacity is treated as discrete whole number in Shortest Successive Path,
meaning that a capacity of $1$ cannot be split. 

## Example

We regard the following Stakeholder Object Assignment Problem:

$$ \mathbb{O} = \lbrace o_1, o_2, o_3\rbrace, \qquad r(o_1) = 6, \quad r(o_2) = 5,\quad
r(o_3) = 3 $$

$$ \mathbb{S} = \lbrace s_1, s_2\rbrace, \qquad I(s_1) = \lbrace o_1, o_2\rbrace, \quad I(s_2) = \lbrace o_2,
o_3\rbrace $$

The resulting flow graph to operate on with Shortest Successive Path is the
following:

```mermaid
flowchart LR
    src([src])
    s1((s1))
    s2((s2))
    o1(o1)
    o2(o2)
    o3(o3)
    snk([snk])

    src -->|0| s1
    src -->|0| s2

    s1 -->|6| o1
    s1 -->|5| o2
    s2 -->|5| o2
    s2 -->|3| o3

    o1 -->|0| snk
    o2 -->|0| snk
    o3 -->|0| snk
```