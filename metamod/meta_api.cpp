#include <extdll.h>
#include <meta_api.h>

#define AUTOR "Elinsrc"
#define URL "https://github.com/Elinsrc/HLBridge_metamod"
#define PLUGIN_NAME "HLBridge"
#define PLUGIN_SHORT_NAME "[HLBRIDGE]"
#ifdef GIT_BRANCH
#define PLUGIN_BRANCH GIT_BRANCH
#else
#define PLUGIN_BRANCH "unknown"
#endif
#ifdef GIT_COMMIT
#define PLUGIN_COMMIT GIT_COMMIT
#else
#define PLUGIN_COMMIT "notset"
#endif

#ifdef GIT_COMMITS_COUNT
#define PLUGIN_BUILD_NUMBER GIT_COMMITS_COUNT
#else
#define PLUGIN_BUILD_NUMBER "notset"
#endif

meta_globals_t *gpMetaGlobals;
gamedll_funcs_t *gpGamedllFuncs;
mutil_funcs_t *gpMetaUtilFuncs;
enginefuncs_t *g_pengfuncsTable;

int gmsgSayText = 0;

cvar_t allow_connectionless = { "allow_connectionless", "1", FCVAR_SERVER };
cvar_t connectionless_args  = { "connectionless_args", "", FCVAR_SERVER|FCVAR_PROTECTED };

plugin_info_t Plugin_info =
{
	META_INTERFACE_VERSION,
	PLUGIN_NAME,
	PLUGIN_BUILD_NUMBER,
	__DATE__,
	AUTOR,
	URL,
	PLUGIN_SHORT_NAME,
	PT_ANYTIME,
	PT_ANYTIME,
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

	SERVER_PRINT("\n");
	SERVER_PRINT("\n");
	SERVER_PRINT("============ ");
	SERVER_PRINT(PLUGIN_NAME);
	SERVER_PRINT(" ============\n");
	SERVER_PRINT("\n");
	SERVER_PRINT(" Status: Loaded!\n");
	SERVER_PRINT("\n");
	SERVER_PRINT(" Autor: ");
	SERVER_PRINT(AUTOR);
	SERVER_PRINT("\n");
	SERVER_PRINT(" URL: ");
	SERVER_PRINT(URL);
	SERVER_PRINT("\n");
	SERVER_PRINT(" Build: ");
	SERVER_PRINT(__DATE__);
	SERVER_PRINT(" ");
	SERVER_PRINT(__TIME__);
	SERVER_PRINT("\n");
	SERVER_PRINT(" Branch: ");
	SERVER_PRINT(PLUGIN_BRANCH);
	SERVER_PRINT("\n");
	SERVER_PRINT(" Commit: ");
	SERVER_PRINT(PLUGIN_COMMIT);
	SERVER_PRINT("\n");
	SERVER_PRINT(" Build number: ");
	SERVER_PRINT(PLUGIN_BUILD_NUMBER);
	SERVER_PRINT("\n");
	SERVER_PRINT("\n");
	SERVER_PRINT("\n");

	memcpy(pFunctionTable, &gMetaFunctionTable, sizeof(META_FUNCTIONS));

	return TRUE;
}

C_DLLEXPORT int Meta_Detach(PLUG_LOADTIME now, PL_UNLOAD_REASON reason)
{
	SERVER_PRINT("\n");
	SERVER_PRINT("\n");
	SERVER_PRINT("============ ");
	SERVER_PRINT(PLUGIN_NAME);
	SERVER_PRINT(" ============\n");
	SERVER_PRINT("\n");
	SERVER_PRINT(" Status: Unloaded!\n");
	SERVER_PRINT("\n");
	SERVER_PRINT("\n");

	return TRUE;
}
