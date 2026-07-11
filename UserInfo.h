#pragma once
#include <string>


// Holds the identity used to stamp a commit. An instance is passed in when
// committing, so the user never types the author or date by hand.
class UserInfo
{
public:

    UserInfo(const std::string& InAuthor, const std::string& InDate);

    std::string GetAuthor() const 
    { 
        return mAuthor;
    }
    std::string GetDate() const 
    {
        return mDate; 
    }

private:

    std::string mAuthor;
    std::string mDate;
};

