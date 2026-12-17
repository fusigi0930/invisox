#include "ccxx.h"
#include "interp_comm.h"
#include "debug.h"
#include "invisox_common.h"
#include "scriptstdstring.h"
#include "scriptarray.h"
#include "scriptany.h"
#include "scriptdictionary.h"
#include "scripthelper.h"
#include "aswrappedcall.h"
#include "scriptmath.h"
#include "scriptmathcomplex.h"
#include "scriptbuilder.h"

#include <QFile>
#include <QByteArray>
#include <QThread>

#include <any>
#include <functional>
#include <string>
#include "angelscript.h"
#include "debugger.h"

#include "asopencv.h"
#include "cruncxxthread.h"

#define AS_MODNAME      "INVISOX_C_MOD"
#define AS_STRINGMOD    "INVISOX_C_STRING_MODE"

#define ENUM_EVENT      "event"
#define ENUM_KEY        "key"
#define ENUM_ACTION     "action"
#define ENUM_MODE       "mode"

struct SFuncMap {
    const char* name;
    asSFuncPtr func;
    asECallConvTypes callConv;
    int maxVariArgs;
};

static const SFuncMap g_funcMap[] = {
    { "void print", asFUNCTION(CCxx::cppPrint), asCALL_GENERIC, 16 },
    { "void send_event(int event_type, int value, int action, int duration)", asFUNCTIONPR(CCxx::cppSendEventKey, (int, int, int, int), void), asCALL_CDECL, 0},
    { "void send_event(int event_type, int x, int y, int action, int duration)", asFUNCTIONPR(CCxx::cppSendEventMouse, (int, int, int, int, int), void), asCALL_CDECL, 0},
    { "void set_event_mode(int mode)", asFUNCTIONPR(CCxx::cppSetEventMode, (int), void), asCALL_CDECL, 0},
    { "void wait(int msec)", asFUNCTIONPR(CCxx::cppSleep, (int), void), asCALL_CDECL, 0},
    { "void run_thread(fnThread @func)", asFUNCTIONPR(CCxx::cppThread, (asIScriptFunction*), void), asCALL_CDECL, 0},
    { nullptr, asSFuncPtr(), asCALL_GENERIC, 0 }
};

struct SConst {
    const char *name;
    int value;
};

static const struct SConst g_constKey[] = {
    { "VK_BACK",     0x08 },
    { "VK_TAB",     0x09 },
    { "VK_CLEAR",     0x0C },
    { "VK_RETURN",     0x0D },
    { "VK_SHIFT",     0x10 },
    { "VK_CONTROL",     0x11  },
    { "VK_MENU",     0x12  },
    { "VK_PAUSE",     0x13  },
    { "VK_CAPITAL",     0x14  },
    { "VK_KANA",     0x15  },
    { "VK_HANGUL",     0x15  },
    { "VK_JUNJA",     0x17  },
    { "VK_FINAL",     0x18  },
    { "VK_HANJA",     0x19  },
    { "VK_KANJI",     0x19  },
    { "VK_ESCAPE",     0x1B  },
    { "VK_CONVERT",     0x1C  },
    { "VK_NONCONVERT",     0x1D  },
    { "VK_ACCEPT",     0x1E  },
    { "VK_MODECHANGE",     0x1F  },
    { "VK_SPACE",     0x20  },
    { "VK_PRIOR",     0x21  },
    { "VK_NEXT",     0x22  },
    { "VK_END",     0x23  },
    { "VK_HOME",     0x24  },
    { "VK_LEFT",     0x25  },
    { "VK_UP",     0x26  },
    { "VK_RIGHT",     0x27  },
    { "VK_DOWN",     0x28  },
    { "VK_SELECT",     0x29  },
    { "VK_PRINT",     0x2A  },
    { "VK_EXECUTE",     0x2B  },
    { "VK_SNAPSHOT",     0x2C  },
    { "VK_INSERT",     0x2D  },
    { "VK_DELETE",     0x2E  },
    { "VK_HELP",     0x2F  },
    { "VK_0",     0x30 },
    { "VK_1",     0x31 },
    { "VK_2",     0x32 },
    { "VK_3",     0x33 },
    { "VK_4",     0x34 },
    { "VK_5",     0x35 },
    { "VK_6",     0x36 },
    { "VK_7",     0x37 },
    { "VK_8",     0x38 },
    { "VK_9",     0x39 },
    { "VK_A",     0x41 },
    { "VK_B",     0x42 },
    { "VK_C",     0x43 },
    { "VK_D",     0x44 },
    { "VK_E",     0x45 },
    { "VK_F",     0x46 },
    { "VK_G",     0x47 },
    { "VK_H",     0x48 },
    { "VK_I",     0x49 },
    { "VK_J",     0x4A },
    { "VK_K",     0x4B },
    { "VK_L",     0x4C },
    { "VK_M",     0x4D },
    { "VK_N",     0x4E },
    { "VK_O",     0x4F },
    { "VK_P",     0x50 },
    { "VK_Q",     0x51 },
    { "VK_R",     0x52 },
    { "VK_S",     0x53 },
    { "VK_T",     0x54 },
    { "VK_U",     0x55 },
    { "VK_V",     0x56 },
    { "VK_W",     0x57 },
    { "VK_X",     0x58 },
    { "VK_Y",     0x59 },
    { "VK_Z",     0x5A },
    { "VK_LWIN",     0x5B  },
    { "VK_RWIN",     0x5C  },
    { "VK_APPS",     0x5D  },
    { "VK_SLEEP",     0x5F  },
    { "VK_NUMPAD0",     0x60 },
    { "VK_NUMPAD1",     0x61 },
    { "VK_NUMPAD2",     0x62 },
    { "VK_NUMPAD3",     0x63 },
    { "VK_NUMPAD4",     0x64 },
    { "VK_NUMPAD5",     0x65 },
    { "VK_NUMPAD6",     0x66 },
    { "VK_NUMPAD7",     0x67 },
    { "VK_NUMPAD8",     0x68 },
    { "VK_NUMPAD9",     0x69 },
    { "VK_MULTIPLY",     0x6A },
    { "VK_ADD",     0x6B },
    { "VK_SEPARATOR",     0x6C },
    { "VK_SUBTRACT",     0x6D },
    { "VK_DECIMAL",     0x6E },
    { "VK_DIVIDE",     0x6F },
    { "VK_F1",     0x70 },
    { "VK_F2",     0x71 },
    { "VK_F3",     0x72 },
    { "VK_F4",     0x73 },
    { "VK_F5",     0x74 },
    { "VK_F6",     0x75 },
    { "VK_F7",     0x76 },
    { "VK_F8",     0x77 },
    { "VK_F9",     0x78 },
    { "VK_F10",     0x79 },
    { "VK_F11",     0x7A },
    { "VK_F12",     0x7B },
    { "VK_F13",     0x7C },
    { "VK_F14",     0x7D },
    { "VK_F15",     0x7E },
    { "VK_F16",     0x7F },
    { "VK_F17",     0x80 },
    { "VK_F18",     0x81 },
    { "VK_F19",     0x82 },
    { "VK_F20",     0x83 },
    { "VK_F21",     0x84 },
    { "VK_F22",     0x85 },
    { "VK_F23",     0x86 },
    { "VK_F24",     0x87 },
    { "VK_NUMLOCK",     0x90 },
    { "VK_SCROLL",     0x91 },
    { "VK_LSHIFT",     0xA0 },
    { "VK_RSHIFT",     0xA1 },
    { "VK_LCONTROL",     0xA2 },
    { "VK_RCONTROL",     0xA3 },
    { "VK_LMENU",     0xA4 },
    { "VK_RMENU",     0xA5 },
    { "VK_BROWSER_BACK",     0xA6  },
    { "VK_BROWSER_FORWARD",     0xA7  },
    { "VK_BROWSER_REFRESH",     0xA8  },
    { "VK_BROWSER_STOP",     0xA9  },
    { "VK_BROWSER_SEARCH",     0xAA  },
    { "VK_BROWSER_FAVORITES",     0xAB  },
    { "VK_BROWSER_HOME",     0xAC  },
    { "VK_VOLUME_MUTE",     0xAD  },
    { "VK_VOLUME_DOWN",     0xAE  },
    { "VK_VOLUME_UP",     0xAF  },
    { "VK_MEDIA_NEXT_TRACK",     0xB0  },
    { "VK_MEDIA_PREV_TRACK",     0xB1  },
    { "VK_MEDIA_STOP",     0xB2  },
    { "VK_MEDIA_PLAY_PAUSE",     0xB3  },
    { "VK_MEDIA_LAUNCH_MAIL",     0xB4  },
    { "VK_MEDIA_LAUNCH_MEDIA_SELECT",     0xB5  },
    { "VK_MEDIA_LAUNCH_APP1",     0xB6  },
    { "VK_MEDIA_LAUNCH_APP2",     0xB7  },
    { "VK_OEM_1",     0xBA },
    { "VK_OEM_PLUS",     0xBB },
    { "VK_OEM_COMMA",     0xBC },
    { "VK_OEM_MINUS",     0xBD },
    { "VK_OEM_PERIOD",     0xBE },
    { "VK_OEM_2",     0xBF },
    { "VK_OEM_3",     0xC0 },
    { "VK_OEM_4",     0xDB },
    { "VK_OEM_5",     0xDC },
    { "VK_OEM_6",     0xDD },
    { "VK_OEM_7",     0xDE },
    { "VK_OEM_8",     0xDF },
    { "VK_OEM_102",     0xE2 },
    { "VK_PROCESSKEY",     0xE5 },
    { "VK_PACKET",     0xE7 },
    { "VK_ATTN",     0xF6  },
    { "VK_CRSEL",     0xF7  },
    { "VK_EXSEL",     0xF8  },
    { "VK_EREOF",     0xF9  },
    { "VK_PLAY",     0xFA  },
    { "VK_ZOOM",     0xFB  },
    { "VK_NONAME",     0xFC  },
    { "VK_PA1",     0xFD  },
    { "VK_OEM_CLEAR",     0xFE  },
    { nullptr, 0},
};

static const struct SConst g_constEvent[] = {
    { "KEY",		0 },
    { "MOUSE",		1 },
    { nullptr, 0},
};

static const struct SConst g_constAction[] = {
    { "DOWN",	0 },
    { "UP",		1 },
    { "CLICK",	2 },
    { "RDOWN",	3 },
    { "RUP",	4 },
    { "RCLICK",	5 },
    { "MOVE",	6 },
    { nullptr, 0},
};

static const struct SConst g_constMode[] = {
    { "WM",	1 },
    { "FUNC",	0 },
    { nullptr, 0},
};

int CCxx::s_nEventMode = _MODE_INPUT_EVENT_FUNC;

CCxx::CCxx() {
    mAS = nullptr;
    mDebugger = nullptr;
}

CCxx::~CCxx() {

}

static void callbackASMessage(const asSMessageInfo *msg, void *param) {
    if (nullptr == msg) return;
    QString szType;
    switch(msg->type) {
        default:
            szType = "[INFO]";
            break;
        case asMSGTYPE_ERROR:
            szType = "[ERR]";
            break;
        case asMSGTYPE_WARNING:
            szType = "[WARN]";
            break;
    }

    QString section  = msg->section ? msg->section : "";
    QString text = msg->message ? msg->message : "";
    _DMSG("%s %s (%d, %d): %s", QSZ(szType), QSZ(section), msg->row, msg->col, QSZ(text));
}

int CCxx::init() {
    if (nullptr != mAS) {
        close();
    }
    mAS = asCreateScriptEngine();
    if (nullptr == mAS) {
        _DMSG("init angelscript failed!");
        return 1;
    }
    int ret;
    RegisterStdString(mAS);
    RegisterScriptArray(mAS, true);
    RegisterScriptDictionary(mAS);
    RegisterScriptAny(mAS);
    RegisterScriptMath(mAS);
    RegisterScriptMathComplex(mAS);

    mAS->SetMessageCallback(asFUNCTION(callbackASMessage), nullptr, asCALL_CDECL);
    ret = mAS->RegisterFuncdef("void fnThread()");
    _DMSG("register function type fnThread %d", ret);
    // register custom function
    int i=0;
    while (nullptr != g_funcMap[i].name) {
        if (0 >= g_funcMap[i].maxVariArgs) {
            ret = mAS->RegisterGlobalFunction(
                g_funcMap[i].name,
                g_funcMap[i].func,
                g_funcMap[i].callConv
            );
            _DMSG("register function [%s] %d", g_funcMap[i].name, ret);
        }
        else {
            QStringList lstArg;
            for (int c = 0; c < g_funcMap[i].maxVariArgs; c++) {
                if (0 < c) {
                    lstArg.append("const ?&in");
                }
                QString fullDecl = QString("%1(%2)").arg(g_funcMap[i].name, lstArg.join(", "));
                ret = mAS->RegisterGlobalFunction(
                            QSZ(fullDecl),
                            g_funcMap[i].func,
                            g_funcMap[i].callConv
                );
                _DMSG("register overload function [%s] %d", g_funcMap[i].name, ret);
            }
        }
        i++;
    }
    // register consts
    i = 0;
    mAS->RegisterEnum(ENUM_KEY);
    while (nullptr != g_constKey[i].name) {
        ret = mAS->RegisterEnumValue(ENUM_KEY, g_constKey[i].name, g_constKey[i].value);
        i++;
    }

    i = 0;
    mAS->RegisterEnum(ENUM_EVENT);
    while (nullptr != g_constEvent[i].name) {
        mAS->RegisterEnumValue(ENUM_EVENT, g_constEvent[i].name, g_constEvent[i].value);
        i++;
    }

    i = 0;
    mAS->RegisterEnum(ENUM_MODE);
    while (nullptr != g_constMode[i].name) {
        mAS->RegisterEnumValue(ENUM_MODE, g_constMode[i].name, g_constMode[i].value);
        i++;
    }

    i = 0;
    mAS->RegisterEnum(ENUM_ACTION);
    while (nullptr != g_constAction[i].name) {
        mAS->RegisterEnumValue(ENUM_ACTION, g_constAction[i].name, g_constAction[i].value);
        i++;
    }

    // register objects
    // register cvmatch
    ret = mAS->RegisterObjectType("CVMatch", sizeof(CVMatch), asOBJ_VALUE | asOBJ_APP_CLASS_CDAK);
    _DMSG("register cvmatch object %d", ret);
    ret = mAS->RegisterObjectBehaviour("CVMatch", asBEHAVE_CONSTRUCT, "void f()", asFUNCTION(CVMatch::constructCVMatch), asCALL_CDECL_OBJLAST);
    _DMSG("register cvmatch construct %d", ret);
    ret = mAS->RegisterObjectBehaviour("CVMatch", asBEHAVE_CONSTRUCT, "void f(const CVMatch &in)", asFUNCTION(CVMatch::copyConstructCVMatch), asCALL_CDECL_OBJLAST);
    _DMSG("register cvmatch copy construct %d", ret);
    ret = mAS->RegisterObjectBehaviour("CVMatch", asBEHAVE_DESTRUCT, "void f()", asFUNCTION(CVMatch::destructCVMatch), asCALL_CDECL_OBJLAST);
    _DMSG("register cvmatch destruct %d", ret);
    ret = mAS->RegisterObjectMethod("CVMatch", "CVMatch &opAssign(const CVMatch &in)", asMETHODPR(CVMatch, operator=, (const CVMatch &), CVMatch &), asCALL_THISCALL);
    _DMSG("register cvmatch operator= %d", ret);
    ret = mAS->RegisterObjectProperty("CVMatch", "bool bFound", asOFFSET(CVMatch, bFound));
    _DMSG("register cvmatch property bFound %d", ret);
    ret = mAS->RegisterObjectProperty("CVMatch", "int x", asOFFSET(CVMatch, x));
    _DMSG("register cvmatch property x %d", ret);
    ret = mAS->RegisterObjectProperty("CVMatch", "int y", asOFFSET(CVMatch, y));
    _DMSG("register cvmatch property y %d", ret);
    ret = mAS->RegisterObjectProperty("CVMatch", "double fScore", asOFFSET(CVMatch, fScore));
    _DMSG("register cvmatch property fScore %d", ret);
    // register asopencv
    ret = mAS->RegisterObjectType("ASOpenCV", sizeof(ASOpenCV), asOBJ_VALUE | asOBJ_APP_CLASS_CDAK);
    _DMSG("register asopencv object %d", ret);
    ret = mAS->RegisterObjectBehaviour("ASOpenCV", asBEHAVE_CONSTRUCT, "void f()", asFUNCTION(ASOpenCV::constructASOpenCV), asCALL_CDECL_OBJLAST);
    _DMSG("register asopencv construct %d", ret);
    ret = mAS->RegisterObjectBehaviour("ASOpenCV", asBEHAVE_CONSTRUCT, "void f(const ASOpenCV &in)", asFUNCTION(ASOpenCV::copyConstructASOpenCV), asCALL_CDECL_OBJLAST);
    _DMSG("register asopencv copy construct %d", ret);
    ret = mAS->RegisterObjectBehaviour("ASOpenCV", asBEHAVE_DESTRUCT, "void f()", asFUNCTION(ASOpenCV::destructASOpenCV), asCALL_CDECL_OBJLAST);
    _DMSG("register asopencv destruct %d", ret);
    ret = mAS->RegisterObjectMethod("ASOpenCV", "ASOpenCV &opAssign(const ASOpenCV &in)", asMETHODPR(ASOpenCV, operator=, (const ASOpenCV &), ASOpenCV &), asCALL_THISCALL);
    _DMSG("register asopencv operator= %d", ret);
    ret = mAS->RegisterObjectMethod("ASOpenCV",
                              "CVMatch match(const string &in src, const string &in pattern, int top, int left, int width, int height)",
                              asMETHOD(ASOpenCV, match),
                              asCALL_THISCALL
                              );
    _DMSG("register asopencv method match %d", ret);
    ret = mAS->RegisterObjectMethod("ASOpenCV",
                              "void show_screen()",
                              asMETHOD(ASOpenCV, showScreen),
                              asCALL_THISCALL
                              );
    _DMSG("register asopencv method show screen %d", ret);
    ret = mAS->RegisterObjectMethod("ASOpenCV",
                              "void cap_screen()",
                              asMETHOD(ASOpenCV, capScreen),
                              asCALL_THISCALL
                              );
    _DMSG("register asopencv method cap screen %d", ret);
    ret = mAS->RegisterObjectMethod("ASOpenCV",
                              "void rect()",
                              asMETHOD(ASOpenCV, rect),
                              asCALL_THISCALL
                              );
    _DMSG("register asopencv method rect %d", ret);
    return 0;
}

void CCxx::close() {
    if (nullptr != mAS) {
        mAS->ShutDownAndRelease();
        mAS = nullptr;
    }
}

void CCxx::runString(QString szScript) {
    if (nullptr == mAS) {
        _DMSG("angel script engine is null pointer");
        return;
    }
    if (szScript.isEmpty()) {
        _DMSG("empty script string");
        return;
    }
    QByteArray data = szScript.toUtf8();

    asIScriptModule *mod = mAS->GetModule(AS_STRINGMOD, asGM_ALWAYS_CREATE);
    if (nullptr == mod) {
        _DMSG("angel script get module failed");
        return;
    }
    mod->AddScriptSection("string_script", data.constData(), data.size());
    mod->Build();

    asIScriptFunction *func = mod->GetFunctionByDecl("void main()");
    if (nullptr == func) {
        _DMSG("angel script get entry funtcion failed");
        return;
    }
    asIScriptContext *ctx = mAS->CreateContext();
    if (nullptr == ctx) {
        _DMSG("angel script context create failed");
        return;
    }
    ctx->Prepare(func);
    ctx->Execute();
    ctx->Release();
}

void CCxx::runFile(QString szFile) {
    if (nullptr == mAS) {
        _DMSG("angel script engine is null pointer");
        return;
    }
    if (szFile.isEmpty()) {
        _DMSG("no file name");
        return;
    }
    if (!QFile::exists(szFile)) {
        _DMSG("file does not exist");
        return;
    }
    CScriptBuilder builder;
    builder.StartNewModule(mAS, AS_MODNAME);
    _DMSG("add setion from file: %s", QSZ(szFile));
    QByteArray f = QSZ(szFile);
    int ret = builder.AddSectionFromFile(f.constData());
    _DMSG("angel script add section from file: %d", ret);
    ret = builder.BuildModule();
    _DMSG("angel script build module: %d", ret);

    asIScriptModule *mod = builder.GetModule();
    if (nullptr == mod) {
        _DMSG("angel script get module failed");
        return;
    }
#ifdef QT_DEBUG
    uint32_t count = static_cast<uint32_t>(mod->GetFunctionCount());
    _DMSG("funtion count: %d", count);
    for (int i=0; i<count; i++) {
        asIScriptFunction *fn = mod->GetFunctionByIndex(i);
        _DMSG("[%d] %s", i, fn->GetDeclaration(true, true, true));
    }
#endif
    asIScriptFunction *func = mod->GetFunctionByDecl("void main()");
    if (nullptr == func) {
        _DMSG("angel script get entry funtcion failed");
        return;
    }
    asIScriptContext *ctx = mAS->CreateContext();
    if (nullptr == ctx) {
        _DMSG("angel script context create failed");
        return;
    }
    ctx->Prepare(func);
    ctx->Execute();
    ctx->Release();
}

QString CCxx::getResult() {
    return m_szPrintOut;
}

static QString asAnyCast(asIScriptEngine *eng, int typeID, void *value) {
    if (nullptr == eng || nullptr == value) {
        _DMSG("value or eng is null, %p %p", eng, value);
        return "";
    }

    switch(typeID) {
        case asTYPEID_VOID:
            return "";
        case asTYPEID_INT8:
            return QString::number(*static_cast<asINT8 *>(value));
        case asTYPEID_INT16:
            return QString::number(*static_cast<asINT16 *>(value));
        case asTYPEID_INT32:
            return QString::number(*static_cast<asINT32 *>(value));
        case asTYPEID_INT64:
            return QString::number(*static_cast<asINT64 *>(value));
        case asTYPEID_UINT8:
            return QString::number(*static_cast<asBYTE *>(value));
        case asTYPEID_UINT16:
            return QString::number(*static_cast<asWORD *>(value));
        case asTYPEID_UINT32:
            return QString::number(*static_cast<asDWORD *>(value));
        case asTYPEID_UINT64:
            return QString::number(*static_cast<asQWORD *>(value));
        case asTYPEID_FLOAT:
            return QString::number(*static_cast<float *>(value));
        case asTYPEID_DOUBLE:
            return QString::number(*static_cast<double *>(value));
        case asTYPEID_BOOL:
            return QString::number(*static_cast<bool *>(value));
    }
    asITypeInfo *tinfo = eng->GetTypeInfoById(typeID & ~asTYPEID_OBJHANDLE);
    if (tinfo) {
        if(0 == std::strcmp("string", tinfo->GetName())) {
            std::string &s = *static_cast<std::string*>(value);
            QString ret = QString::fromStdString(s);
            _DMSG("arg string: %s", QSZ(ret));
            return ret;
        }
    }
    return "[unknow type]";
}

void CCxx::cppPrint(asIScriptGeneric *args) {
    if (nullptr == args) {
        _DMSG("angel script generic point is null");
        return;
    }

    asIScriptEngine *eng = args->GetEngine();
    int count = args->GetArgCount();
    if (1 > count) {
        _DMSG("argument count < 1");
        return;
    }
    _DMSG("argument count %d", count);

    int typeID = args->GetArgTypeId(0);
    void *addr = args->GetArgAddress(0);
    void *valPtr = (typeID & asTYPEID_OBJHANDLE) ? *static_cast<void **>(addr) : addr;
    QStringList lstRes;
    lstRes.append(asAnyCast(eng, typeID, valPtr));

    for (int i=1; i<count; i++) {
        int typeID = args->GetArgTypeId(i);
        void *addr = args->GetArgAddress(i);
        void *valPtr = (typeID & asTYPEID_OBJHANDLE) ? *static_cast<void **>(addr) : addr;
        lstRes.append(asAnyCast(eng, typeID, valPtr));
    }


    QString szOut = lstRes.join(' ');
    _DMSG("print string: %s", QSZ(szOut));
    qDebug() << szOut;
}

void CCxx::cppSendEventKey(int type, int value, int action, int duration) {
    if (_TYPE_EVENT_KEY != type) {
        _DMSG("unsupport type!");
        return;
    }

    SKeyEvent e;
    e.key = value;
    e.action = action;
    e.miniSec = duration;
    cmSendEvent(_TYPE_EVENT_KEY, CCxx::s_nEventMode, &e);
}

void CCxx::cppSendEventMouse(int type, int x, int y, int action, int duration) {
    if (_TYPE_EVENT_MOUSE != type) {
        _DMSG("unsupport type!");
        return;
    }

    SMouseEvent e;
    e.x = x;
    e.y = y;
    e.action = action;
    e.miniSec = duration;
    cmSendEvent(_TYPE_EVENT_MOUSE, CCxx::s_nEventMode, &e);
}

void CCxx::cppSetEventMode(int mode) {
    if (_MODE_INPUT_EVENT_MODE_BEGIN > mode || _MODE_INPUT_EVENT_MODE_END < mode) {
        _DMSG("unsupport mode");
        CCxx::s_nEventMode = _MODE_INPUT_EVENT_FUNC;
    }
    else {
        CCxx::s_nEventMode = mode;
    }
}

void CCxx::cppSleep(int msec) {
    QThread::msleep(msec);
}

void CCxx::cppThread(asIScriptFunction *func) {
    if (nullptr == func) {
        _DMSG("angel script thread function is null");
        return;
    }

    asIScriptEngine *eng = func->GetEngine();
    auto *t = new CRunCxxThread(eng, func);
    QObject::connect(t, &QThread::finished, t, &QObject::deleteLater);
    t->start();

    func->Release();
}
