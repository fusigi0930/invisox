#ifndef __CCINTERPRETER_H__
#define __CCINTERPRETER_H__

#include "cinterp_global.h"
#include "cbaseinterp.h"
#include "debug.h"
#include <QObject>

class CCxx;

class CINTERPSHARED_EXPORT CCInterpreter : public CBasedInterpreter
{
	Q_OBJECT

private:
    CCxx *mC;
public:
	CCInterpreter();
	virtual ~CCInterpreter();



protected:
	virtual int run(QString szFile);

public:
	QString getStdout();

};

#endif // __CCINTERPRETER_H__
