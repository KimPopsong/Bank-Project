#ifndef _EVENT_H
#define _EVENT_H
////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <chrono>

////////////////////////////////////////////////////////////////

/**
 @namespace Idis

 아이디스 기본 네임스페이스.
 */

namespace Idis {

    class Event
    {
        /**
         @name 상수.
        */
        //@{
    public:
        enum class EventType {
            CONNECTED,
            DISCONNECTED,
            MOTION_DETECTED,
            MOTION_ENDED,
            VIDEO_LOSS,
            VIDEO_RECOVERED
        };

        /**
        @name 속성.
        */
        //@{
    private:
        int _cameraId;
        EventType _eventType;
        std::chrono::system_clock::time_point _timestamp;
    };

} // end of Idis

////////////////////////////////////////////////////////////////
#endif // _EVENT_H


// <EOF>

