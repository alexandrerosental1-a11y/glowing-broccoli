/// Calculates stress for anisortopic crack propagation
/// Includes artificial viscosity and Mie Gruneisen Equation of State

#pragma once

#include "ComputeStressBase.h"
#include "MathUtils.h"
#include "RankTwoTensor.h"
#include "PiecewiseBilinear.h"
#include "RankFourTensor.h"
#include "ExternalPetscSolverApp.h"
#include "petscblaslapack.h"

class ComputeMieGruneisenPFFractureStress : public ComputeStressBase
{
public:
  static InputParameters validParams();
  ComputeMieGruneisenPFFractureStress(const InputParameters & parameters);

protected:
  virtual void computeQpStress() override;
  virtual void initQpStatefulProperties() override;

  /// Name of the elasticity tensor material property
  const std::string _elasticity_tensor_name;
  const MaterialProperty<RankFourTensor> & _elasticity_tensor;

  const VariableValue & _c;
  const MaterialProperty<Real> & _l;
  const MaterialProperty<Real> & _pressure;
  const MaterialProperty<Real> & _gc;

  bool _use_current_hist;
  bool _use_snes_vi_solver;

  MaterialProperty<Real> & _H;
  const MaterialProperty<Real> & _H_old;
  const MaterialProperty<Real> & _barrier;
  MaterialProperty<Real> & _E;
  MaterialProperty<Real> & _dEdc;
  MaterialProperty<Real> & _d2Ed2c;
  MaterialProperty<RankTwoTensor> & _dstress_dc;
  MaterialProperty<RankTwoTensor> & _d2Fdcdstrain;
  const MaterialProperty<Real> & _D;
  const MaterialProperty<Real> & _dDdc;
  const MaterialProperty<Real> & _d2Dd2c;
  const MaterialProperty<Real> & _I;
  const MaterialProperty<Real> & _dIdc;
  const MaterialProperty<Real> & _d2Id2c;
  const Real _Gamma;
  const MaterialProperty<Real> & _density;
  const MaterialProperty<Real> & _specific_heat;
  const VariableValue & _temperature;
  const Real _ref_temperature;
  const Real _s;

  const MaterialProperty<RankTwoTensor> & _strain_increment;
  const MaterialProperty<RankTwoTensor> & _elastic_strain_old;
  const MaterialProperty<RankTwoTensor> & _mechanical_strain_old;

  const Real _C0;
  const Real _C1;
  const Real _Le;
  // const Real _sound_speed;

  MaterialProperty<Real> & _bulk_modulus;
  MaterialProperty<Real> & _pressure_eos;

  MaterialProperty<RankTwoTensor> & _stress_eos_elastic;
  MaterialProperty<RankTwoTensor> & _stress_cpl_elastic;

  const Real _k_alpha;
  const Real _thr_gas;
  
  MaterialProperty<Real> & _yield_1;
  MaterialProperty<Real> & _yield_2;
  MaterialProperty<Real> & _yield_3;
  MaterialProperty<Real> & _yield_total;
  MaterialProperty<Real> & _theta_norm;
  MaterialProperty<Real> & _V;
  
  const Real _thr_linear;
   
  const Real _yield3_thr;
  MaterialProperty<Real> & _dyield1;
  MaterialProperty<Real> & _ss_prop;
  const Real _beta_av;
  const Real _beta_p;

  MaterialProperty<Real> & _a_pos;
  MaterialProperty<Real> & _a_neg;
  MaterialProperty<Real> & _F_pos_tension;
  MaterialProperty<Real> & _Term1;
  MaterialProperty<Real> & _Term2;
  MaterialProperty<Real> & _Term3;
  MaterialProperty<Real> & _Term4;
  MaterialProperty<Real> & _Term5;
  MaterialProperty<Real> & _eta_check;

};
