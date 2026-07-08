#include <string>
#include <SDL2/SDL.h>
#include "PSDL_Texture.h"
#include "ButtonState.h"
#pragma once

class PSDL_Button
{
private:
    PSDL_Texture inactiveTexture;
    PSDL_Texture hoveredTexture;
    PSDL_Texture pressedTexture;
    SDL_Rect rect;
    ButtonState state = INACTIVE;
    bool isButtonPressed = false;
    bool shouldRunFunction = false;
    int mouseX, mouseY;
    Uint32 buttons;

public:
    PSDL_Button(std::string pathToInactiveTexture, std::string pathToHoveredTexture,
                std::string pathToPressedTexture, double xPosition, double yPosition,
                double width, double hight, SDL_Renderer *renderer, PSDL_WINDOW *window)
        : inactiveTexture(pathToInactiveTexture, renderer, xPosition, yPosition, width, hight, window),
          hoveredTexture(pathToHoveredTexture, renderer, xPosition, yPosition, width, hight, window),
          pressedTexture(pathToPressedTexture, renderer, xPosition, yPosition, width, hight, window)
    {
        // I am getting the dimentions for the button from the texture, because it is doing internal calculations how big it should based on it's relations to the screen
        // It dose not matter which texture I pick, only that I pick one from the 3.
        rect.h = inactiveTexture.getHight();
        rect.w = inactiveTexture.getWidth();
        rect.x = inactiveTexture.getXPosition();
        rect.y = inactiveTexture.getYPosition();
    }
    ~PSDL_Button() = default;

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
            inactiveTexture.render();
            break;
        case HOVERED:
            hoveredTexture.render();
            break;
        case PRESSED:
            pressedTexture.render();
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
            inactiveTexture.render(maxTransparansyLevel);
            break;
        case HOVERED:
            hoveredTexture.render(maxTransparansyLevel);
            break;
        case PRESSED:
            pressedTexture.render(maxTransparansyLevel);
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