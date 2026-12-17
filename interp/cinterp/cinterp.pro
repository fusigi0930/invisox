#-------------------------------------------------
#
# Project created by QtCreator 2026-12-03
#
#-------------------------------------------------

QT       += network

QT       -= gui

TARGET = cinterp
TEMPLATE = lib

CONFIG += c++17

INCLUDEPATH += ../../inc \
			   ../../auto/inc

DEFINES += CINTERP_LIBRARY

SOURCES += ccinterpreter.cpp \
    ../../inc/cbaseinterp.cpp \
    asopencv.cpp \
    ccxx.cpp \
    cruncxxthread.cpp

HEADERS += ccinterpreter.h\
	asopencv.h \
	ccxx.h \
        cinterp_global.h \
    ../../inc/cbaseinterp.h \
	cruncxxthread.h

# angelscript environment
AS_ROOT = $$_PRO_FILE_PWD_/angelscript
AS_INC = $${AS_ROOT}
AS_LIB = $${AS_ROOT}
AS_BIN = $${AS_ROOT}
AS_LIBS = -L$${AS_LIB} \
			-langelscript

SOURCES += \
	$${AS_ROOT}/debugger.cpp \
	$${AS_ROOT}/scriptany.cpp \
	$${AS_ROOT}/scriptarray.cpp \
	$${AS_ROOT}/scriptbuilder.cpp \
	$${AS_ROOT}/scriptdictionary.cpp \
	$${AS_ROOT}/scripthelper.cpp \
	$${AS_ROOT}/scriptmath.cpp \
	$${AS_ROOT}/scriptmathcomplex.cpp \
	$${AS_ROOT}/scriptstdstring.cpp \
	$${AS_ROOT}/scriptstdstring_utils.cpp

HEADERS += \
	$${AS_ROOT}/angelscript.h \
	$${AS_ROOT}/debugger.h \
	$${AS_ROOT}/scriptany.h \
	$${AS_ROOT}/scriptarray.h \
	$${AS_ROOT}/scriptbuilder.h \
	$${AS_ROOT}/scriptdictionary.h \
	$${AS_ROOT}/scripthelper.h \
	$${AS_ROOT}/scriptmath.h \
	$${AS_ROOT}/scriptmathcomplex.h \
	$${AS_ROOT}/scriptstdstring.h \
	$${AS_ROOT}/aswrappedcall.h

unix {
    target.path = /usr/lib
    INSTALLS += target

}
win32 {
	CONFIG += dll
}

CONFIG(debug, debug|release) {
	DESTDIR = $$_PRO_FILE_PWD_/../../out/debug
	MOC_DIR = $$_PRO_FILE_PWD_/../../out/obj/cinterp/moc
	OBJECTS_DIR = $$_PRO_FILE_PWD_/../../out/obj/cinterp/debug
} else {
	DESTDIR = $$_PRO_FILE_PWD_/../../out/release
	MOC_DIR = $$_PRO_FILE_PWD_/../../out/obj/cinterp/moc
	OBJECTS_DIR = $$_PRO_FILE_PWD_/../../out/obj/cinterp/release
}

INCLUDEPATH += $${AS_INC}
LIBS += -L$$DESTDIR
LIBS += $${AS_LIBS}
LIBS += -linterp_comm

GITVER = $$system("genver.bat")
GITVER = $$replace(GITVER, "v", "")
GITVER = $$replace(GITVER, "-", ".")
GITVER = $$split(GITVER, .)
GITVER = $$member(GITVER, 0).$$member(GITVER, 1).$$member(GITVER, 2).$$member(GITVER, 3)

VERSION = $$GITVER
CONFIG += skip_target_version_ext
QMAKE_TARGET_PRODUCT = "invisOX"
QMAKE_TARGET_DESCRIPTION = "invisOX - C++ interpreter"
QMAKE_TARGET_COPYRIGHT = "Copyright(c) 2026 ChuYuan Chiang. All rights reserved"
QMAKE_TARGET_COMPANY = "ChuYuan Chiang Personal."

QMAKE_POST_LINK += $$_PRO_FILE_PWD_/post_build.bat $$replace(_PRO_FILE_PWD_, /, \\) $$replace(DESTDIR, /, \\)
