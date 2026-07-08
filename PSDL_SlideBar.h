#include <string>
#include "PSDL_Texture.h"
#include "PSDL_Text.h"
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL.h>
#pragma once
class PSDL_SlideBar
{
private:
    PSDL_Texture longPart;
    PSDL_Texture shortPart;
    PSDL_Text title;
    int mouseX, mouseY;
    bool shouldDrag = false;
    bool isInBounds = false;

public:
    PSDL_SlideBar(TTF_Font *font, SDL_Color color, std::string text, std::string pathToLongPart, std::string pathToShortPart,
                  double xPosition, double yPosition, double width, double hight, PSDL_WINDOW *window)
        : longPart(pathToLongPart, window->getRenderer(), xPosition, yPosition, width, hight, window),
          shortPart(pathToShortPart, window->getRenderer(), 0, yPosition, 0, hight, window),
          title(text, font, color, window->getRenderer(), xPosition, 0, MIDDLE, window)
    {
        shortPart.setWidth(longPart.getWidth() * 3.5 / 100);
        shortPart.setXPosition(longPart.getXPosition() + (longPart.getWidth() / 2));
        title.setYPosition(longPart.getYPosition() - title.getHight());
    }
    ~PSDL_SlideBar()
    {
        longPart.~PSDL_Texture();
        shortPart.~PSDL_Texture();
        title.~PSDL_Text();
    }

    // TODO: Make slider react when mouse is pressed on long part instead of hovering on short part.
    void slide(SDL_Event *e)
    {
        SDL_GetMouseState(&mouseX, &mouseY);

        switch (e->type)
        {
        case SDL_MOUSEBUTTONDOWN:
            if (e->button.button == SDL_BUTTON_LEFT &&
                mouseX > longPart.getXPosition() &&
                mouseX < longPart.getXPosition() + longPart.getWidth() &&
                mouseY > longPart.getYPosition() &&
                mouseY < longPart.getYPosition() + longPart.getHight())
            {
                shortPart.setXPosition(mouseX - shortPart.getWidth() / 2);
                shouldDrag = true;
            }
            break;

        case SDL_MOUSEBUTTONUP:
            if (e->button.button == SDL_BUTTON_LEFT)
            {
                shouldDrag = false;
            }
            break;

        case SDL_MOUSEMOTION:
            if (shouldDrag and mouseX > longPart.getXPosition() &&
                mouseX < longPart.getXPosition() + longPart.getWidth() &&
                mouseY > longPart.getYPosition() &&
                mouseY < longPart.getYPosition() + longPart.getHight())
            {
                shortPart.setXPosition(mouseX - shortPart.getWidth() / 2);
            }
            break;
        }
    }

    void render(Uint8 maxTransparncyLevel)
    {
        longPart.render(maxTransparncyLevel);
        shortPart.render(maxTransparncyLevel);
        title.render(maxTransparncyLevel);
    }

    void render()
    {
        longPart.render();
        shortPart.render();
        title.render();
    }
};