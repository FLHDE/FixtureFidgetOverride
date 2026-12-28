#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#define IMPORT __declspec(dllimport)

IMPORT UINT CreateID(LPCSTR str);

class IMPORT INI_Reader
{
public:
    INI_Reader();
    ~INI_Reader();

    bool open(LPCSTR path, bool throwExceptionOnFail = false);
    bool read_header();
    bool read_value();
    LPCSTR get_value_string(UINT index = 0);
    void close();

private:
    BYTE data[0x1565];
};
