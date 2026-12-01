# Algorithm Input Generator

The `AlgorithmInputGenerator` generates randomized inputs for Stakeholder
Grouping or the reference implementations based on each combination of the
options provided in `AlgorithmInputGeneratorOptions`. A single combination of
chosen options is represented by the struct `AlgorithmInputGeneratorParams`. The
generation on the input relies on a seed what makes each generated input
reproducible.

## Options

The most important options that `AlgorithmInputGeneratorOptions` allows
specifying are:

 * Which different amounts of objects,
 * which different amounts of stakeholders and
 * how many different versions / iterations of input data with randomly
   generated interests 
  
shall be generated for the same combination of the other options.
 
Furthermore, the `AlgorithmInputGenerator` allows influencing the distribution
of the object ratings and the interests of the stakeholder in the objects and
can create scenarios where:

 * Some objects are generally more attractive than others
 * Stakeholders are generally interested only in few objects or a lot of objects
 * The ratings are quantized to a number of possible values. Also, binary
   ratings are possible where only two possible values exist.

A complete documentation of all possible parameters for the generation of the
input is found in `include/base/AlgorithmInputGeneratorParams.h`.