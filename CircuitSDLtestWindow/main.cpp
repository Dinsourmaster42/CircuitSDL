#include "SDL.h"
#include <SDL_image.h>
#include <stdio.h>
#include <iostream>
#include <direct.h>
#include <vector>

#include "RenderWindow.h"
#include "entity.h"
Uint32 formatsize = 5;
Uint32 lastSpawnTime = 0;
Uint32 spawnCooldown = 300;


bool ismouseinsidepin(int mouseX, int mouseY, std::vector<Entity> &circcuit_componets)
{
    for (int i = 0; i < circcuit_componets.size(); i++) {
        std::vector<ConnectionPoint> pins = circcuit_componets[i].getPins();
        for (int j = 0; j < pins.size(); j++) {
            int dx = mouseX - pins[j].x;
            int dy = mouseY - pins[j].y;
            if (dx * dx + dy * dy < 400) { // within 10px radius
                return true;
            }
            
        }
    }
     return false;
}


int main(int argc, char* argv[])
{   
    int mouseX,mouseY;
    bool windowrunning = true;
    bool rightmouseheld = false;
    bool mousedelete = false;
    int selectedindex = -1;
    int slectedtableindex = -1;
    bool deletemode = false;

    if (SDL_Init(SDL_INIT_VIDEO) > 0)
        std::cout << "SDL_INIT HAS FAILED" << std::endl;
       
    if (!(IMG_Init(IMG_INIT_PNG)))
        std::cout << "IMG_init HAS FAILED" << std::endl;

        RenderWindow window("Cicruit Main", 1280, 720);
        SDL_Texture* resistor = window.loadTexture("gfx/resistor.png");
        SDL_Texture* capacitor = window.loadTexture("gfx/capacitor.png");
        SDL_Texture* inductor = window.loadTexture("gfx/inductor.png");
        SDL_Texture* battery = window.loadTexture("gfx/battery.png");
        SDL_Texture* ground = window.loadTexture("gfx/ground.png");
        SDL_Texture* tablebackground = window.loadTexture("gfx/tablebackground.png");
        SDL_Texture* play = window.loadTexture("gfx/play.png");
        SDL_Texture* batterytable = window.loadTexture("gfx/batterytable.png");
        SDL_Texture* resistortable = window.loadTexture("gfx/resistortable.png");
        SDL_Texture* capacitortable = window.loadTexture("gfx/capacitortable.png");
        SDL_Texture* inductortable = window.loadTexture("gfx/inductorrtable.png");
        SDL_Texture* groundtable = window.loadTexture("gfx/groundtable.png");


        SDL_Surface* scissorSurface = IMG_Load("gfx/garbagecursor.png");
        SDL_Cursor* garbagecursor = SDL_CreateColorCursor(scissorSurface, 0, 0);

        std::vector<Entity> circcuit_componets = {};

        Entity formating[] = {
                               Entity(50, 5, 40, 40, batterytable),
                               Entity(105, 5, 40, 40, resistortable),
                               Entity(155, 5, 40, 40, capacitortable),
                               Entity(205, 5, 40, 40, inductortable), 
                               Entity(255, 5, 40, 40, groundtable), };


        Entity tableheader(0, 0, 1280, 50, tablebackground);
        Entity playbutton(5, 5, 40, 40, play);

        SDL_Cursor* arrowCursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_ARROW);
        SDL_Cursor* deleteCursor = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_HAND);
        
        SDL_Event event; 
        while (windowrunning)
        {
            window.clear();
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_QUIT)
                    windowrunning = false;

                if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT)
                    rightmouseheld = true;

                if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT)
                    rightmouseheld = false;

                if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_DELETE) 
                    deletemode = !deletemode;
   
            }

            deletemode ? SDL_SetCursor(garbagecursor) : SDL_SetCursor(arrowCursor);

            SDL_GetMouseState(&mouseX, &mouseY);

            Entity circuitcopy[5] = {
               Entity((float)(mouseX - 50), (float)(mouseY - 50), 100, 100, battery),
               Entity((float)(mouseX - 50),(float)(mouseY - 50), 100, 100, resistor),
               Entity((float)(mouseX - 50), (float)(mouseY - 50), 100, 100, capacitor),
               Entity((float)(mouseX - 50), (float)(mouseY - 50), 100, 100, inductor),
               Entity((float)(mouseX - 50),(float)(mouseY - 50), 100, 100, ground), };

            if ( selectedindex == -1)
            {
                for (int i = 0; i < circcuit_componets.size(); i++)
                {
                    if (circcuit_componets[i].ismouseinside(mouseX, mouseY))
                    {
                        selectedindex = i;
                        break;
                    }
                }
            }
            if (selectedindex >= 0 && selectedindex < circcuit_componets.size())
            {
                if (rightmouseheld == true && circcuit_componets[selectedindex].ismouseinside(mouseX, mouseY) && deletemode == false)
                {

                    circcuit_componets[selectedindex] = Entity((float)(mouseX - 50), (float)(mouseY - 50), 100, 100, circcuit_componets[selectedindex].getTex());
                }

                if (deletemode == true && circcuit_componets[selectedindex].ismouseinside(mouseX, mouseY) && rightmouseheld == true)
                {
                    circcuit_componets.erase(circcuit_componets.begin() + selectedindex);
                    selectedindex = -1;
                }
            }

            if (selectedindex >= 0 && selectedindex < circcuit_componets.size() && !circcuit_componets[selectedindex].ismouseinside(mouseX, mouseY))
            {
                selectedindex = -1;
            }

            if (slectedtableindex == -1 )
            {
                for (int i = 0; i < formatsize; i++)
                {
                    if (formating[i].ismouseinside(mouseX, mouseY))
                    {
                        slectedtableindex = i;
                        break;
                    }
                }
            }
            if (slectedtableindex >= 0 )
            {
                if (rightmouseheld == true && formating[slectedtableindex].ismouseinside(mouseX, mouseY))
                {
                    if (SDL_GetTicks() - lastSpawnTime > spawnCooldown)
                    {

                        circcuit_componets.push_back(circuitcopy[slectedtableindex]);
                        lastSpawnTime = SDL_GetTicks();
                    }
                }
            }

            if (slectedtableindex >= 0 && !formating[slectedtableindex].ismouseinside(mouseX, mouseY))
            {
                slectedtableindex = -1;
            }


            if ( ismouseinsidepin(mouseX, mouseY, circcuit_componets) && rightmouseheld == true )
            {
                
                std::cout << "hello" << std::endl; 
            }

            
            
            for (Entity& e: circcuit_componets)
            {
                window.render(e);
            }


            window.render(tableheader);


            for (int i = 0; i < formatsize; i++)
            {
                window.render(formating[i]);
            }
            window.render(playbutton);
            

            window.display();
        }

        window.cleanUp();
        SDL_Quit();
    return 0;
}
