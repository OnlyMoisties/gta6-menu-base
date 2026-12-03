#pragma once
#ifndef MENU_BUILD
#define MENU_BUILD 0
#endif
#define MENU_STR2(x) #x
#define MENU_STR(x) MENU_STR2(x)
#define MENU_VERSION "v0.1." MENU_STR(MENU_BUILD)
