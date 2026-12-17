#ifndef __CRUNCXXTHREAD_H__
#define __CRUNCXXTHREAD_H__
#include <QThread>

class asIScriptEngine;
class asIScriptFunction;

class CRunCxxThread : public QThread
{
private:
	asIScriptEngine *mAS;
    asIScriptFunction *mFunc;

public:
    CRunCxxThread(asIScriptEngine *as, asIScriptFunction *func);
	virtual ~CRunCxxThread();

	virtual void run();
};

#endif // __CRUNCXXTHREAD_H__
