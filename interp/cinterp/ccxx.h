#ifndef __CCXX_H__
#define __CCXX_H__

#include <QString>
#include <map>
#include <vector>

#define GLOBAL_CXXOBJ "__CXX_OBJECT__"

class QThread;
class asIScriptEngine;
class CDebugger;
class asIScriptGeneric;
class asIScriptFunction;

class CCxx
{
private:

protected:
    asIScriptEngine *mAS;
    CDebugger *mDebugger;
    QString m_szPrintOut;
    std::map<QString, QThread*> m_mapCxxThread;

    static int s_nEventMode;
public:
    CCxx();
    virtual ~CCxx();

    int init();
    void close();

    void runString(QString szScript);
    void runFile(QString szFile);
    QString getResult();

    // additional functions
    static void cppPrint(asIScriptGeneric *args);
    static void cppSetEventMode(int mode);
    static void cppSendEventKey(int type, int value, int action, int duration);
    static void cppSendEventMouse(int type, int x, int y, int action, int duration);
    static void cppSleep(int msec);
    static void cppThread(asIScriptFunction *func);
    //static void cppSendEventJS()
};

#endif // __CCXX_H__
