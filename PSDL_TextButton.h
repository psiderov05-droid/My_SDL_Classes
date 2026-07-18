#include <string>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "PSDL_Text.h"
#include "ButtonState.h"
#include <bits/stdc++.h>
#pragma once

class PSDL_TextButton
{
private:
    SDL_Rect rect;
    PSDL_Text buttonText;
    ButtonState state = CHANGE_TO_TRANSPARENT;
    bool isMouseHoveringButton = false;
    bool isButtonPressed = false;
    bool shouldRunFunction = false;
    int mouseX, mouseY;
    Uint32 buttons;
    std::function<void()> onClick;

    void checkMousePosition(SDL_Event event)
    {
        isMouseHoveringButton = mouseX > rect.x && mouseX < (rect.x + rect.w) && mouseY > rect.y && mouseY < (rect.y + rect.h);
        if (isMouseHoveringButton and state == INACTIVE)
        {
            state = CHANGE_TO_SOLID;
        }
        if (event.type == SDL_MOUSEBUTTONDOWN)
        {
            if (event.button.button == SDL_BUTTON_LEFT and state == HOVERED)
            {
                isButtonPressed = true;
                shouldRunFunction = true;
                state = RUN_FUNCTION;
            }
        }
        if (!isMouseHoveringButton and (state == HOVERED or state == PRESSED))
        {
            state = CHANGE_TO_TRANSPARENT;
        }
    }

public:
    PSDL_TextButton(std::string textForButton, TTF_Font *font, SDL_Color color, double xPosition,
                    double yPosition, SDL_Renderer *renderer, PSDL_WINDOW *window, std::function<void()> onClick)
        : buttonText(textForButton, font, color, window->getRenderer(), xPosition, yPosition, MIDDLE,
                     window)
    {
        // I am getting the dimentions for the button from the texture, because it is doing internal calculations how big it should based on it's relations to the screen
        // It dose not matter which texture I pick, only that I pick one from the 3.
        rect.h = buttonText.getHight();
        rect.w = buttonText.getWidth();
        rect.x = buttonText.getXPosition();
        rect.y = buttonText.getYPosition();
        this->onClick = onClick;
    }
    ~PSDL_TextButton() = default;

    void handleEvents(SDL_Event *e)
    {
        buttons = SDL_GetMouseState(&mouseX, &mouseY);

        checkMousePosition(*e);
        switch (state)
        {
        case CHANGE_TO_TRANSPARENT:
            buttonText.setTransparancyLeve(150);
            state = INACTIVE;
            break;
        case INACTIVE:
            break;
        case CHANGE_TO_SOLID:
            buttonText.setTransparancyLeve(255);
            state = HOVERED;
            break;
        case HOVERED:
            break;
        case RUN_FUNCTION:
            onClick();
            shouldRunFunction = false;
            state = PRESSED;
            break;
        case PRESSED:
            break;
        }
    }

    void render()
    {
        buttonText.render();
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