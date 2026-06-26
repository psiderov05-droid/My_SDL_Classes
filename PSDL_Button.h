#include <string>
#include <SDL2/SDL.h>
#include "PSDL_Texture.h"

enum ButtonState
{
    INACTIVE,
    HOVERED,
    PRESSED
};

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
                std::string pathToPressedTexture, int xPosition, int yPosition,
                double width, double hight, SDL_Renderer *renderer)
        : inactiveTexture(pathToInactiveTexture, renderer, xPosition, yPosition, width, hight),
          hoveredTexture(pathToHoveredTexture, renderer, xPosition, yPosition, width, hight),
          pressedTexture(pathToPressedTexture, renderer, xPosition, yPosition, width, hight)
    {
        rect.h = hight;
        rect.w = width;
        rect.x = xPosition;
        rect.y = yPosition;
    }
    ~PSDL_Button()
    {
        inactiveTexture.~PSDL_Texture();
        hoveredTexture.~PSDL_Texture();
        pressedTexture.~PSDL_Texture();
    }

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