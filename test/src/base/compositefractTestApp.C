//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html
#include "compositefractTestApp.h"
#include "compositefractApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "MooseSyntax.h"

InputParameters
compositefractTestApp::validParams()
{
  InputParameters params = compositefractApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

compositefractTestApp::compositefractTestApp(const InputParameters & parameters) : MooseApp(parameters)
{
  compositefractTestApp::registerAll(
      _factory, _action_factory, _syntax, getParam<bool>("allow_test_objects"));
}

compositefractTestApp::~compositefractTestApp() {}

void
compositefractTestApp::registerAll(Factory & f, ActionFactory & af, Syntax & s, bool use_test_objs)
{
  compositefractApp::registerAll(f, af, s);
  if (use_test_objs)
  {
    Registry::registerObjectsTo(f, {"compositefractTestApp"});
    Registry::registerActionsTo(af, {"compositefractTestApp"});
  }
}

void
compositefractTestApp::registerApps()
{
  registerApp(compositefractApp);
  registerApp(compositefractTestApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
// External entry point for dynamic application loading
extern "C" void
compositefractTestApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  compositefractTestApp::registerAll(f, af, s);
}
extern "C" void
compositefractTestApp__registerApps()
{
  compositefractTestApp::registerApps();
}
