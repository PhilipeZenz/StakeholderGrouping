# Hungarian Algorithm (reference implementation)

The Stakeholder Object Assignment Problem can be solved with an adaption of the
Hungarian Algorithm.

The Hungarian Algorithm solves the problem of assignment of jobs $J$ to workers
$W$ where each job comes with a different effort for each worker:

$$ e(w, j) = e_{w, j} $$ 

The Hungarian Algorithm finds the assignment of jobs where the total effort is
minimized by operating on a matrix in which the efforts are organized, e.g.:

$$ \begin{array}{r|ccc}
 & j_1 & j_2 & j_3 \\ 
 \hline 
 w_1 &e_{1, 1} & e_{1, 2} & e_{1, 3}\\
w_2 &e_{2, 1} & e_{2, 2} & e_{2, 3}\\
w_3 &e_{3, 1} & e_{3, 2} & e_{3, 3}\\
\end{array} $$

A general description of the Hungarian Algorithm can be found here:

* https://www.hungarianalgorithm.com/hungarianalgorithm.php
* https://cp-algorithms.com/graph/hungarian-algorithm.html

## Adaption

The Hungarian Algorithm can be adapted to the Stakeholder Object Assignment
Problem with:

 * the objects $\mathbb{O}$, 
 * the stakeholders $\mathbb{S}$, 
 * the ratings $r(o)$ and 
 * the interests $I(s)$

For the adaption, 

 1. the stakeholders $\mathbb{S}$ are represented by the workers $W$
 2. the objects are represented by the jobs $J$,
 3. the ratings $r(o)$ are represented by the efforts $e(w, j)$

### Calculation of the efforts

With regard to the ratings $r(o)$ / the efforts $e(w, j)$, there are three
differences that have to be considered:

1. While in the Hungarian Algorithm, the effort $e(w, j)$ can depend both on the
   worker and on the job, in the Stakeholder Object Assignment Problem, the
   ratings $r(o)$ depend only on the object. The Hungarian algorithm does not
   require the efforts to depend on the workers though, therefore we do not need
   to handle this difference in a special way.
2. While in the Stakeholder Object Assignment Problem, the total rating shall be
   maximized, the Hungarian Algorithm minimizes the total effort. This issue is
   addressed by inverting the ratings $r(o)$.
3. In the Hungarian Algorithm, each job $j \in J$ can be legally assigned to any
   worker $w \in W$. In the Stakeholder Object Assignment Problem, each
   stakeholder $s \in \mathbb{S}$ has to choose according to his interests
   $I(s)$ though. To address this, we set the effort for the objects that cannot
   be chosen by a stakeholder to $\infty$ or to a very high number. 
   
   Because the Hungarian Algorithm will still assign these effortful jobs to
   workers if no better solution exists, we need to post validate the solution.
   If the Hungarian Algorithm chose a solution where an illegal assignment of an
   object to a stakeholder was done, no solution to the Stakeholder Object
   Assignment Problem exists.

To conclude, the efforts are calculated with:

$$ e(w, j) = e(s, o) = \begin{cases} -r(o) & \text{if } o \in I(s) \\
    \infty & \text{if } o \notin I(s) \\
  \end{cases}$$

### Adaption for rectangular matrices

While in the Stakeholder Object Assignment Problem, there can be more objects
than stakeholders, the original Hungarian Algorithm expects the number of jobs
and workers to be equal and operates on a square matrix.

The Hungarian Algorithm can be easily adapted to a non-square-shaped problem by
omitting the subtraction of the column minima in the preparation of the matrix.
While for square-shaped problems, the subtraction of the column minima can help
the algorithm to find a result faster, for non-square-shaped problems, it
falsifies the results.

## Example

We regard the following Stakeholder Object Assignment Problem:

$$ \mathbb{O} = \lbrace o_1, o_2, o_3\rbrace , \qquad r(o_1) = 6, \quad r(o_2) = 5,\quad
r(o_3) = 3$$

$$ \mathbb{S} = \lbrace s_1, s_2\rbrace , \qquad I(s_1) = \lbrace o_1, o_2\rbrace , \quad I(s_2) =
\lbrace o_2, o_3\rbrace $$

The resulting matrix is:

$$ \begin{array}{r|ccc} & o_1 & o_2 & o_3 \\ 
\hline 
s_1 & -6 & -5 & \infty\\
s_2 &\infty & -5 & -3\\
\end{array} $$