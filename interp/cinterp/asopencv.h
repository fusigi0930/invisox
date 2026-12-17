#ifndef __ASOPENCV_H__
#define __ASOPENCV_H__

#include <string>

struct CVMatch {
    bool bFound;
    int x;
    int y;
    double fScore;

    static void constructCVMatch(void *m);
    static void copyConstructCVMatch(const CVMatch &other, void *m);
    static void destructCVMatch(CVMatch *obj);
};

class ASOpenCV
{
private:
    void *m_capScreen;
public:
    ASOpenCV();
    virtual ~ASOpenCV();

    CVMatch match(const std::string &src, const std::string &pattern, int top, int left, int width, int height);
    void showScreen();
    void capScreen();
    void rect(int x, int y, int w, int h);

    static void constructASOpenCV(void *m);
    static void copyConstructASOpenCV(const ASOpenCV &other, void *m);
    static void destructASOpenCV(ASOpenCV *obj);
};

#endif // __ASOPENCV_H__
