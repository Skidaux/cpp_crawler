#include <iostream>
#include <fstream>
#include <unistd.h>

namespace Metrics
{
    inline long long readMemory()
    {

        std::ifstream statm("/proc/self/statm");
        long long rss_pages = 0;
        if (statm >> rss_pages >> rss_pages)
        {
            return rss_pages * sysconf(_SC_PAGE_SIZE);
        }
        return 0;
    };
}