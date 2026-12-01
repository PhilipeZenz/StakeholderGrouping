#pragma once
#include <assert.h>
#include <random>
#include <variant>

/// <summary>
/// Base class for probability distributions.
/// </summary>
class ProbabilityDistribution
{
  public:
    /// <summary>
    /// Returns a random double between 0.0 and 1.0.
    /// </summary>
    /// <param name="generator">Generator for random numbers.</param>
    /// <returns></returns>
    virtual double get(std::mt19937& generator) = 0;

    /// <summary>
    /// Returns the name of the distribution.
    /// </summary>
    /// <returns></returns>
    virtual const char* name() const = 0;
};

/// <summary>
/// Creates equally distributed random numbers.
/// </summary>
class RealDistribution : public ProbabilityDistribution
{
  public:
    double get(std::mt19937& generator) override { return dist(generator); }
    const char* name() const override { return "RealDistribution"; }

  private:
    std::uniform_real_distribution<double> dist{0.0, 1.0};
};

/// <summary>
/// Creates exponentially distributed random numbers where large
/// values are less likely.
/// </summary>
class ExponentialDistribution : public ProbabilityDistribution
{
  public:
    /// <summary>
    /// See class description.
    /// </summary>
    /// <param name="lambda">
    /// With high lambda, small values become extremely likely,
    /// with low lambda, the distribution approaches a real distribution.
    /// </param>
    ExponentialDistribution(double lambda = 1.0)
        : lambda(lambda), dist(0.0, std::log(1.0 + (2.0 - 1.0) * lambda) / lambda)
    {
        assert(lambda > 0);
    }

    double get(std::mt19937& generator) override
    {
        double input = dist(generator);
        return (std::exp(lambda * input) - 1.0) / lambda;
    }

    const char* name() const override { return "ExponentialDistribution"; }

  private:
    double lambda;
    std::uniform_real_distribution<double> dist;
};

/// <summary>
/// Creates exponentially distributed random numbers (reflected)
/// where small values are less likely.
/// </summary>
class ReflectedExponentialDistribution : public ProbabilityDistribution
{
  public:
    /// <summary>
    /// See class description.
    /// </summary>
    /// <param name="lambda">
    /// With high lambda, large values become extremely likely,
    /// with low lambda, the distribution approaches a real distribution.
    /// </param>
    ReflectedExponentialDistribution(double lambda = 1.0) : dist(lambda) {}

    double get(std::mt19937& generator) override { return 1.0 - dist.get(generator); }

    const char* name() const override { return "ReflectedExponentialDistribution"; }

  private:
    ExponentialDistribution dist;
};

/// <summary>
/// Creates normal distributed random values where values
/// around the middle (0.5) are most likely.
/// </summary>
class NormalDistribution : public ProbabilityDistribution
{
  public:
    /// <summary>
    /// See class description.
    /// </summary>
    /// <param name="standardDeviation">
    /// With high standardDeviation, the distribution approaches a real distribution,
    /// with low standardDeviation, values accumulate more around 0.5.
    /// </param>
    NormalDistribution(double standardDeviation = 1.0) : dist(0.0, standardDeviation) {}

    double get(std::mt19937& generator) override
    {
        double rawVal = dist(generator);
        double cdfVal = 0.5 * (1.0 + std::erf(rawVal / std::sqrt(2.0)));
        return cdfVal;
    }

    const char* name() const override { return "NormalDistribution"; }

  private:
    std::normal_distribution<double> dist;
};

/// <summary>
/// Creates normal distributed random values (inverted) where extreme
/// values around 0.0 or 1.0 are most likely.
/// </summary>
class InvertedNormalDistribution : public ProbabilityDistribution
{
  public:
    /// <summary>
    /// See class description.
    /// </summary>
    /// <param name="standardDeviation">
    /// With high standardDeviation, the distribution approaches a real distribution,
    /// with low standardDeviation, values accumulate more around 0.0 and 1.0.
    /// </param>
    InvertedNormalDistribution(double standardDeviation = 1.0) : dist(standardDeviation) {}

    double get(std::mt19937& generator) override
    {
        double val = dist.get(generator) + 0.5;
        if (val > 1.0)
        {
            val -= 1.0;
        }
        return val;
    }

    const char* name() const override { return "InvertedNormalDistribution"; }

  private:
    NormalDistribution dist;
};
