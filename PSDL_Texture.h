#include <string>
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#pragma once

class PSDL_Texture
{
private:
    static const int maxMovementOffset = 20; // used as a boundry for the talking animations
    int originalPosition;
    int destination;
    float transparancyLevel = 0;
    bool moveUp = false;
    bool moveDown = false;
    SDL_Texture *texture;
    SDL_Renderer *renderer;
    SDL_Rect rect;
    PSDL_WINDOW *window;

    void calculateSize(double percentageWidth, double percentageHight, SDL_Rect *rect)
    {
        int windowWidth, windowHight;
        SDL_GetWindowSize(this->window->getWindowHandle(), &windowWidth, &windowHight);
        rect->w = percentageWidth * (windowWidth / 100);
        rect->h = percentageHight * (windowHight / 100);
    }

    void calculatePosition(double unitsForX, double unitsFroY, SDL_Rect *rect)
    {
        int windowWidth, windowHight;
        SDL_GetWindowSize(this->window->getWindowHandle(), &windowWidth, &windowHight);
        rect->x = unitsForX * windowWidth / 100;
        rect->y = unitsFroY * windowHight / 100;
    }

public:
    PSDL_Texture(std::string pathToPhoto, SDL_Renderer *renderer, double xPosition, double yPosition, double width, double hight, PSDL_WINDOW *window)
    {
        SDL_Surface *surface = IMG_Load(pathToPhoto.c_str());
        if (!surface)
        {
            std::cout << "Could not create texture " << pathToPhoto << std::endl;
        }
        this->texture = SDL_CreateTextureFromSurface(renderer, surface);
        this->renderer = renderer;
        SDL_FreeSurface(surface);
        originalPosition = yPosition;
        destination = yPosition + maxMovementOffset;
        this->window = window;
        calculateSize(width, hight, &rect);
        calculatePosition(xPosition, yPosition, &rect);

        SDL_SetTextureBlendMode(this->texture, SDL_BLENDMODE_BLEND);
    }
    ~PSDL_Texture()
    {
        SDL_DestroyTexture(this->texture);
    }

    // Work on the fading in.
    // Make the game take a certain amount of frames per second
    // Then devide the maxTransparancy to the frames per second so that they all take the same time to compleat
    // Also re-set transparancy to 0 when exiting the menu.
    void fadeIn(Uint8 *maxTransparansyLevel)
    {
        if (transparancyLevel < *maxTransparansyLevel)
        {
            if (transparancyLevel < (*maxTransparansyLevel / 2))
            {
                transparancyLevel += 1.5;
            }
            else
            {
                transparancyLevel += 2;
            }
            SDL_SetTextureAlphaMod(this->texture, (Uint8)transparancyLevel);
        }
    }

    void render(Uint8 maxTransparansyLevel)
    {
        fadeIn(&maxTransparansyLevel);
        SDL_RenderCopy(renderer, texture, nullptr, &rect);
    }

    void render()
    {
        SDL_RenderCopy(renderer, texture, nullptr, &rect);
    }

    void setTransparancy(double transparancyLevel)
    {
        SDL_SetTextureAlphaMod(texture, transparancyLevel);
    }

    SDL_Texture *getTexture()
    {
        return this->texture;
    }

    SDL_Rect *getRect()
    {
        return &rect;
    }

    int getXPosition()
    {
        return rect.x;
    }
    void setXPosition(int xPosition)
    {
        rect.x = xPosition;
    }

    int getYPosition()
    {
        return rect.y;
    }
    void setYPosition(int yPosition)
    {
        rect.y = yPosition;
    }

    int getWidth()
    {
        return rect.w;
    }
    void setWidth(int width)
    {
        rect.w = width;
    }

    int getHight()
    {
        return rect.h;
    }
    void setHight(int hight)
    {
        rect.h = hight;
    }

    // Animation functions, can be moved to another class later.
    void talkingAnimation(bool shouldTalk)
    {
        if (shouldTalk)
        {
            if (rect.y == originalPosition || rect.y < originalPosition)
            {
                moveDown = true;
                moveUp = false;
            }
            else if (rect.y == destination || rect.y > destination)
            {
                moveDown = false;
                moveUp = true;
            }
            if (moveDown)
            {
                rect.y++;
            }
            if (moveUp)
            {
                rect.y--;
            }
        }
    }
};