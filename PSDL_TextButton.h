#include <string>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "PSDL_Text.h"
#include "ButtonState.h"
#pragma once

class PSDL_TextButton
{
private:
    SDL_Rect rect;
    PSDL_Text buttonText;
    ButtonState state = INACTIVE;
    bool isButtonPressed = false;
    bool shouldRunFunction = false;
    int mouseX, mouseY;
    Uint32 buttons;

public:
    PSDL_TextButton(std::string textForButton, TTF_Font *font, SDL_Color color, double xPosition,
                    double yPosition, SDL_Renderer *renderer, PSDL_WINDOW *window)
        : buttonText(textForButton, font, color, window->getRenderer(), xPosition, yPosition, MIDDLE,
                     window)
    {
        // I am getting the dimentions for the button from the texture, because it is doing internal calculations how big it should based on it's relations to the screen
        // It dose not matter which texture I pick, only that I pick one from the 3.
        rect.h = buttonText.getHight();
        rect.w = buttonText.getWidth();
        rect.x = buttonText.getXPosition();
        rect.y = buttonText.getYPosition();
    }
    ~PSDL_TextButton() = default;

    void render()
    {
        buttons = SDL_GetMouseState(&mouseX, &mouseY);
        if (mouseX > rect.x && mouseX < (rect.x + rect.w) && mouseY > rect.y && mouseY < (rect.y + rect.h))
        {
            state = HOVERED;
        }
        else
        {
            state = INACTIVE;
        }

        if (isButtonPressed)
        {
            state = PRESSED;
        }

        switch (state)
        {
        case INACTIVE:
            buttonText.setShouldSetTransparancyFlag(true);
            buttonText.render(160);
            break;
        case HOVERED:
            buttonText.render(UINT8_MAX);
            break;
        case PRESSED:
            buttonText.render();
            shouldRunFunction = false;
            break;
        }
    }

    void render(Uint8 maxTransparansyLevel)
    {
        buttons = SDL_GetMouseState(&mouseX, &mouseY);
        if (mouseX > rect.x && mouseX < (rect.x + rect.w) && mouseY > rect.y && mouseY < (rect.y + rect.h))
        {
            state = HOVERED;
        }
        else
        {
            state = INACTIVE;
        }

        if (isButtonPressed)
        {
            state = PRESSED;
        }

        switch (state)
        {
        case INACTIVE:
            buttonText.render(100);
            break;
        case HOVERED:
            buttonText.render(UINT8_MAX);
            break;
        case PRESSED:
            buttonText.render(UINT8_MAX);
            shouldRunFunction = false;
            break;
        }
    }

    ButtonState getState()
    {
        return state;
    }

    bool getIsButtonPressed()
    {
        return isButtonPressed;
    }
    void setIsButtonPressed(bool isButtonPressed)
    {
        this->isButtonPressed = isButtonPressed;
    }
    bool getShouldRunFunction()
    {
        return shouldRunFunction;
    }
    void setShouldRunFunction(bool shouldRunFunction)
    {
        this->shouldRunFunction = shouldRunFunction;
    }
};