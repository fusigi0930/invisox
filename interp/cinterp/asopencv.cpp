#include "asopencv.h"
#include "interp_comm.h"
#include "debug.h"
#include <QRect>

////////////////////////////////////////////////////////////////////////////////
/// \brief CVMatch::constructCVMatch
///
///

void CVMatch::constructCVMatch(void *m) {
    new(m) CVMatch();
}

void CVMatch::copyConstructCVMatch(const CVMatch &other, void *m) {
    new(m) CVMatch(other);
}

void CVMatch::destructCVMatch(CVMatch *obj) {
    obj->~CVMatch();
}

///////////////////////////////////////////////////////////////////////////////
/// \brief ASOpenCV::ASOpenCV
///
///

ASOpenCV::ASOpenCV() {
    m_capScreen = nullptr;
}

ASOpenCV::~ASOpenCV() {
    if (m_capScreen) {
        cmCvFreeMem(m_capScreen);
        m_capScreen = nullptr;
    }
}

void ASOpenCV::constructASOpenCV(void *m) {
    new(m) ASOpenCV();
}

void ASOpenCV::copyConstructASOpenCV(const ASOpenCV &other, void *m) {
    new(m) ASOpenCV(other);
}

void ASOpenCV::destructASOpenCV(ASOpenCV *obj) {
    obj->~ASOpenCV();
}

CVMatch ASOpenCV::match(const std::string &src, const std::string &pattern, int top, int left, int width, int height) {
    SMatchData data;
    CVMatch ret;
    QString qSrc = QString::fromStdString(src);
    QString qPat = QString::fromStdString(pattern);
    int r = cmCvMatch(qSrc, qPat, top, left, width, height, &data);
    ret.bFound = (0 == r? true : false);
    ret.x = data.x;
    ret.y = data.y;
    ret.fScore = data.fScore;
    return ret;
}

void ASOpenCV::showScreen() {
    if (nullptr == m_capScreen) {
        _DMSG("no capture screen ");
        return;
    }

    cmCvShow("show image", m_capScreen);
}

void ASOpenCV::capScreen() {
    if (m_capScreen) {
        cmCvFreeMem(m_capScreen);
        m_capScreen = nullptr;
    }
    m_capScreen = cmCvCapScreen();
}

void ASOpenCV::rect(int x, int y, int w, int h) {
    if (nullptr == m_capScreen) {
        _DMSG("");
        return;
    }

    QRect rect(x, y, w, h);
    cmCvRect(m_capScreen, rect);
}
