#include "compositefractApp.h"
#include "Moose.h"
#include "AppFactory.h"
#include "ModulesApp.h"
#include "MooseSyntax.h"

InputParameters
compositefractApp::validParams()
{
  InputParameters params = MooseApp::validParams();
  params.set<bool>("use_legacy_material_output") = false;
  params.set<bool>("use_legacy_initial_residual_evaluation_behavior") = false;
  return params;
}

compositefractApp::compositefractApp(const InputParameters & parameters) : MooseApp(parameters)
{
  compositefractApp::registerAll(_factory, _action_factory, _syntax);
}

compositefractApp::~compositefractApp() {}

void
compositefractApp::registerAll(Factory & f, ActionFactory & af, Syntax & syntax)
{
  ModulesApp::registerAllObjects<compositefractApp>(f, af, syntax);
  Registry::registerObjectsTo(f, {"compositefractApp"});
  Registry::registerActionsTo(af, {"compositefractApp"});

  /* register custom execute flags, action syntax, etc. here */
}

void
compositefractApp::registerApps()
{
  registerApp(compositefractApp);
}

/***************************************************************************************************
 *********************** Dynamic Library Entry Points - DO NOT MODIFY ******************************
 **************************************************************************************************/
extern "C" void
compositefractApp__registerAll(Factory & f, ActionFactory & af, Syntax & s)
{
  compositefractApp::registerAll(f, af, s);
}
extern "C" void
compositefractApp__registerApps()
{
  compositefractApp::registerApps();
}
