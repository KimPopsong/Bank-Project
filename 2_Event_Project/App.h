#ifndef _APP_H
#define _APP_H
////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <map>

#include "Alarm.h"
#include "Camera.h"
#include "Display.h"
#include "Event.h"
#include "EventManager.h"
#include "Recorder.h"

////////////////////////////////////////////////////////////////

/**
 @namespace Idis

 아이디스 기본 네임스페이스.
 */

namespace Idis {

    class App
    {
        /**
         @name 생성 및 소멸.
         */
        //@{
    public:
        /**
         기본 생성자.
         */
        App();

        /**
         소멸자.
         */
        virtual ~App();
        //@}

        /**
         @name 초기화 및 종료.
         */
        //@{
    public:
        bool init();
        void cleanup();
        //@}

        /**
         @name 상수.
         */
        //@{
    public:
        enum LinkStatus {
            LINK_UNKNOWN = 0,
            LINK_UP,
            LINK_DOWN,
        };
        //@}

    private:
        std::map<int, Camera> _cameras;
        EventManager _eventManager;
        Recorder _recorder;
        Alarm _alarm;
        Display _display;

    public:
        void run();
        void receiveEvent(Event event);
        //@}
    };

} // end of Idis

////////////////////////////////////////////////////////////////
#endif // _APP_H


// <EOF>

