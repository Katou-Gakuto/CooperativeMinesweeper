#pragma once
#include <cstdint>

// ŽžŠÔî•ñ
struct TIME_DATA
{
    constexpr TIME_DATA()
    : Full(0llu)
    {}
    constexpr TIME_DATA(uint64_t full)
    : Full(full)
    {}

    union
    {
        struct
        {
            uint32_t Time;  // ŽžŠÔ
            uint32_t Count; // ƒJƒEƒ“ƒg
        };

        uint64_t Full;
    };

    TIME_DATA operator+(unsigned int time) const
    {
        return TIME_DATA(this->Full + time);
    }
    TIME_DATA& operator+=(unsigned int time)
    {
        this->Full += time;
        return *this;
    }

    TIME_DATA operator+(const TIME_DATA& time) const
    {
        return TIME_DATA(this->Full + time.Full);
    }
    TIME_DATA& operator+=(const TIME_DATA& time)
    {
        this->Full += time.Full;
        return * this;
    }


    TIME_DATA operator-(unsigned int time) const
    {
        return TIME_DATA(this->Full - time);
    }
    TIME_DATA& operator-=(unsigned int time)
    {
        this->Full -= time;
        return *this;
    }

    TIME_DATA operator-(const TIME_DATA& time) const
    {
        return TIME_DATA(this->Full - time.Full);
    }
    TIME_DATA& operator-=(const TIME_DATA& time)
    {
        this->Full -= time.Full;
        return *this;
    }

    bool operator<(const TIME_DATA& time) const
    {
        return this->Full < time.Full;
    }

    bool operator<=(const TIME_DATA& time) const
    {
        return this->Full <= time.Full;
    }

    bool operator>(const TIME_DATA& time) const
    {
        return this->Full > time.Full;
    }

    bool operator>=(const TIME_DATA& time) const
    {
        return this->Full >= time.Full;
    }

    bool operator==(const TIME_DATA& time) const
    {
        return this->Full == time.Full;
    }
};