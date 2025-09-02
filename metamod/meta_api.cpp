#include <extdll.h>
#include <meta_api.h>

meta_globals_t *gpMetaGlobals;
gamedll_funcs_t *gpGamedllFuncs;
mutil_funcs_t *gpMetaUtilFuncs;
enginefuncs_t *g_pengfuncsTable;

int gmsgSayText = 0;

cvar_t allow_connectionless = { "allow_connectionless", "1", FCVAR_SERVER };
cvar_t connectionless_args  = { "connectionless_args", "", FCVAR_SERVER|FCVAR_PROTECTED };

plugin_info_t Plugin_info =
{
	META_INTERFACE_VERSION,			// ifvers
	"HLBridge",						// name
	"0.1",							// version
	__DATE__,						// date
	"Elinsrc",						// author
	"http://",						// url
	"HLBRIDGE",						// logtag
	PT_ANYTIME,						// (when) loadable
	PT_ANYTIME,						// (when) unloadable
};

C_DLLEXPORT int Meta_Query(char *interfaceVersion, plugin_info_t **plinfo, mutil_funcs_t *pMetaUtilFuncs)
{
	*plinfo = &Plugin_info;
	gpMetaUtilFuncs = pMetaUtilFuncs;
	return TRUE;
}

META_FUNCTIONS gMetaFunctionTable =
{
	GetEntityAPI,				// pfnGetEntityAPI		HL SDK; called before game DLL
	NULL,						// pfnGetEntityAPI_Post		META; called after game DLL
	NULL,						// pfnGetEntityAPI2		HL SDK2; called before game DLL
	NULL,						// pfnGetEntityAPI2_Post	META; called after game DLL
	NULL,						// pfnGetNewDLLFunctions	HL SDK2; called before game DLL
	NULL,						// pfnGetNewDLLFunctions_Post	META; called after game DLL
	NULL,						// pfnGetEngineFunctions	META; called before HL engine
	NULL,						// pfnGetEngineFunctions_Post	META; called after HL engine
};

C_DLLEXPORT int Meta_Attach(PLUG_LOADTIME now, META_FUNCTIONS *pFunctionTable, meta_globals_t *pMGlobals, gamedll_funcs_t *pGamedllFuncs)
{
	gpMetaGlobals = pMGlobals;
	gpGamedllFuncs = pGamedllFuncs;

	CVAR_REGISTER(&allow_connectionless);
	CVAR_REGISTER(&connectionless_args);

	gmsgSayText = REG_USER_MSG( "SayText", -1 );

	g_engfuncs.pfnServerPrint("\n");
	g_engfuncs.pfnServerPrint("============ HLBridge ============\n");
	g_engfuncs.pfnServerPrint(" Status: Loaded!\n");
	g_engfuncs.pfnServerPrint(" Build: ");
	g_engfuncs.pfnServerPrint(__DATE__);
	g_engfuncs.pfnServerPrint(" ");
	g_engfuncs.pfnServerPrint(__TIME__);
	g_engfuncs.pfnServerPrint("\n");
	g_engfuncs.pfnServerPrint("==================================\n\n");

	memcpy(pFunctionTable, &gMetaFunctionTable, sizeof(META_FUNCTIONS));

	return TRUE;
}

C_DLLEXPORT int Meta_Detach(PLUG_LOADTIME now, PL_UNLOAD_REASON reason)
{
	g_engfuncs.pfnServerPrint("\n");
	g_engfuncs.pfnServerPrint("============ HLBridge ============\n");
	g_engfuncs.pfnServerPrint(" Status: Unloaded!\n");
	g_engfuncs.pfnServerPrint("==================================\n\n");

	return TRUE;
}
