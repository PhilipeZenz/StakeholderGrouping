
# Bit sets

In many places throughout the implementation of Stakeholder Grouping and the
reference algorithms, bit sets have been used. Depending on the context, bit
sets can be very efficient data structures to represent unordered sets of
natural numbers.

## Functionality

A bit set stores a collection of unordered, unique natural numbers. Instead of
storing the numbers as integers, each bit within an `unsigned long long int`
signals the existence or nonexistence of the number with the corresponding
index.

For example, if the value of the `unsigned long long int` was $5$, the
corresponding set of numbers was $\lbrace 0, 2\rbrace$ because as binary number,

$$5 = 101$$

and in the binary representation, the $1$ digits are at the positions $0$ and
$2$.

A bit set can easily store numbers with a value higher than $64 = 8 \cdot$
`sizeof(unsigned long long int)` using an array of `unsigned long long int`.

## Efficiency

### Memory usage

A bit set stores numbers in a range $[0 ,n[$. The range is defined by the number
of elements in the underlying array of `unsigned long long int`. The memory
usage of a bit set does not depend on the actual amount of numbers in the set
but instead on the limit $n$ of the possible value range.

Due to this property, a bit set may be not the most efficient way to store a set
of natural numbers if the amount of numbers usually stored is much smaller than
the possible value range. 

To demonstrate this, compare the used memory in bytes for the storage of two
numbers out of a range $[0, 1024[$

| Array           | bit set                         |
|-----------------|---------------------------------|
| $2 \cdot 4 = 8$ | $\frac{1024}{64} \cdot 8 = 128$ |

If we wanted to store $100$ numbers of the range $[0, 1024[$ instead, a bit set
is already way more efficient:

| Array               | bit set                         |
|---------------------|---------------------------------|
| $100 \cdot 4 = 400$ | $\frac{1024}{64} \cdot 8 = 128$ |

### Operations

Especially typical set operations like `contains`, `union` and `intersect` can
be considered to be very fast, since they can be implemented with bitwise
operators on a number of `unsigned long long int` that is only $\frac{1}{64}$ of
the possible value range.

| Operation   | implementation |
|-------------|----------------|
| `contains`  | `a & x != 0`   |
| `union`     | `a \|= b`      |
| `intersect` | `a &= b`       |

The enumeration of all numbers in a bit set is less efficient because it
requires looking at each single bit. If a collection of numbers shall provide
fast iteration mechanisms or the amount of stored numbers must be retrieved many
times, a bit set may be not the best approach.

If the amount of numbers in a bit set is not changing, a good approach may also
be to store the size in a separate field. This has been done for the
`StakeholderGrouping::Group` struct that represents a stakeholder group.

To avoid the enumeration of all numbers in a bit set where only one number needs
to be retrieved, the bit sets used in this repository come with an additional
function `first()` that only retrieves the first number in the bit set.

## Implementations

The repository contains three different implementations of a bit set that use
the same public interface and therefore can be exchanged:

* `BitSetStatic<N>` lives entirely on the stack. This can be very fast, but the
  possible value range must be known at compile time and too large ranges can
  easily cause stack overflows.
* `BitSetDynamic` lives on the heap and can have an arbitrary size.
* `BitSetSmart<N>` has a fixed size part on the stack and can be extended
  to the heap.

Which implementation to choose is the best has proved to be very context
dependent. 

While data structures on the stack can be considered to be faster in general, a
`BitSetStatic<N>` may not always be. This is because we need to define the value
range at compile time. If for example we decided to use a `BitSetStatic<1024>`
but eventually only use the first $64$ out of the $1024$ possible values, there
is a lot of unnecessary memory allocation on the stack. Also, moving a static
bit set with `std::move` and a move constructor can be less efficient because
stack data cannot be reused.

To avoid this problem, the hybrid approach `BitSetSmart<N>` can be used. In
certain scenarios during the implementation of the algorithms (which have been
replaced by other implementations though), I have found a `BitSetSmart<64>` to
be more efficient than both a `BitSetStatic<1024>` and a `BitSetDynamic`. But
also this depends on the context because there is an overhead due to the
management of both the stack and heap section. If in most cases, the extension
to the heap is used, a `BitSetDynamic` could be faster.
