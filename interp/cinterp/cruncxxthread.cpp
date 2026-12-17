#include "cruncxxthread.h"
#include "debug.h"
#include "invisox_common.h"
#include <angelscript.h>

CRunCxxThread::CRunCxxThread(asIScriptEngine *as, asIScriptFunction *func)
{
	QThread::setTerminationEnabled();
	mAS = as;
    mFunc = func;
    if (mAS && mFunc) {
        mFunc->AddRef();
    }
}

CRunCxxThread::~CRunCxxThread() {
    if (mFunc) {
        mFunc->Release();
    }
}

void CRunCxxThread::run() {
    if (nullptr == mAS || nullptr == mFunc) {
        _DMSG("angel script angel is null");
        return;
    }

    asIScriptContext *ctx = mAS->CreateContext();
    if (nullptr == ctx) {
        _DMSG("create angel script context failed");
        return;
    }

    int ret = ctx->Prepare(mFunc);
    _DMSG("angel script prepare function %d", ret);

    if (0 <= ret) {
        ctx->Execute();
    }

    ctx->Release();
    asThreadCleanup();
}
