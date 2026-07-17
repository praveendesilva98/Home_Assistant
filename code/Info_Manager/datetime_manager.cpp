#include <ctime>
#include "datetime_manager.h"

using namespace std;


DateTime::DateTime()
{
    refresh();
}

void DateTime::refresh()
{
    time_t timestamp = time(NULL);
    struct tm datetime = *localtime(&timestamp);

    strftime(current_date, 50, "%B %e, %Y", &datetime);
    strftime(current_time, 50, "%I:%M:%S %p", &datetime);
}

const char* DateTime::getDate() const
{
    return current_date;
}

const char* DateTime::getTime() const
{
    return current_time;
}

