import pygame
import sys
from windows import *
from music import *
from plant import *

pygame.init()
pygame.mixer.init()
menu_music()
clock=pygame.time.Clock()
window=pygame.display.set_mode(window_size())
while True:
    pygame.display.set_caption('植物大战僵尸')
    window.blit(menu_bg(),(0,0))
    pygame.display.update()
    for event in pygame.event.get():
        if event.type==pygame.QUIT:
            sys.exit()