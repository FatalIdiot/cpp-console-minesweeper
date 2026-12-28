#pragma once

class IInputHandler {
    public:
        virtual ~IInputHandler() = default;

        virtual bool HandleInput(int key) = 0;
};