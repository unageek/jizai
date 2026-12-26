#pragma once

#include <cmath>
#include <jizai/rbf/covariance_function_base.hpp>
#include <jizai/rbf/rbf.hpp>
#include <vector>

namespace jizai::rbf {

namespace internal {

template <int Dim>
class CovGeneralizedCauchy5 final : public CovarianceFunctionBase<Dim> {
 public:
  static constexpr int kDim = Dim;
  static inline const std::string kShortName = "gc5";

 private:
  using Base = CovarianceFunctionBase<Dim>;
  using Mat = Base::Mat;
  using RbfPtr = Base::RbfPtr;
  using Vector = Base::Vector;

  static constexpr double kA = 2.4822022531844965;

 public:
  using Base::Base;
  using Base::parameters;
  using Base::set_parameters;

  explicit CovGeneralizedCauchy5(const std::vector<double>& params) { set_parameters(params); }

  RbfPtr clone() const override { return std::make_unique<CovGeneralizedCauchy5>(*this); }

  double evaluate_isotropic(const Vector& diff) const override {
    auto psill = parameters().at(0);
    auto range = parameters().at(1);
    auto range2 = range * range;
    auto rho2 = diff.squaredNorm() / range2;

    return psill / sqrt_pow<5>(1.0 + kA * rho2);
  }

  Vector evaluate_gradient_isotropic(const Vector& diff) const override {
    auto psill = parameters().at(0);
    auto range = parameters().at(1);
    auto range2 = range * range;
    auto rho2 = diff.squaredNorm() / range2;

    auto coeff = -kA * 5.0 * psill / (sqrt_pow<7>(1.0 + kA * rho2) * range2);
    return coeff * diff;
  }

  Mat evaluate_hessian_isotropic(const Vector& diff) const override {
    auto psill = parameters().at(0);
    auto range = parameters().at(1);
    auto r2 = diff.squaredNorm();
    auto range2 = range * range;
    auto rho2 = r2 / range2;

    auto coeff = -kA * 5.0 * psill / (sqrt_pow<7>(1.0 + kA * rho2) * range2);
    return coeff * (Mat::Identity() - kA * 7.0 / (kA * r2 + range2) * diff.transpose() * diff);
  }

  std::string short_name() const override { return kShortName; }
};

}  // namespace internal

JIZAI_DEFINE_COVARIANCE_FUNCTION(CovGeneralizedCauchy5);

}  // namespace jizai::rbf
