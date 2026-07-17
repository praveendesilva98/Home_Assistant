#ifndef DATETIME_MANAGER_H
#define DATETIME_MANAGER_H

class DateTime
{
    private:
        char current_date[50];
        char current_time[50];

    public:
        DateTime();
        void refresh();
        const char* getDate() const;
        const char* getTime() const;
};

#endif