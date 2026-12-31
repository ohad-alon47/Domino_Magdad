import time

import pygame
import serial

PORT = ''  

pygame.init()

# in cm
BOARD_WIDTH = 30
BOARD_HEIGHT = 30
DOMINO_WIDTH = 1.7
DOMINO_HEIGHT = 0.6
SPACE_X = 0.5
SPACE_Y = 1.2

SCALE = 20  # pixels per cm
WIDTH = BOARD_WIDTH * SCALE
HEIGHT = BOARD_HEIGHT * SCALE

# in pixels
step_x = (DOMINO_WIDTH + SPACE_X) * SCALE
step_y = (DOMINO_HEIGHT + SPACE_Y) * SCALE
cols = int(WIDTH / step_x)
rows = int(HEIGHT / step_y)

screen = pygame.display.set_mode([WIDTH, HEIGHT + 50])
pygame.display.set_caption('Domino Robot')
timer = pygame.time.Clock()
fps = 60
font = pygame.font.Font('freesansbold.ttf', 24)
send_button = pygame.Rect(10, HEIGHT + 5, 100, 40)
stop_button = pygame.Rect(300, HEIGHT + 5, 100, 40)
selected = []
to_send = []
waiting = False  # True while the robot is placing a domino

arduinoData = None
if PORT != '':
    arduinoData = serial.Serial(PORT, 115200)
    time.sleep(2) 


def draw_screen():
    for x in range(cols):
        for y in range(rows):
            color = 'white'
            if (x, y) in selected:
                color = 'red'
            top = (rows - 1 - y) * step_y  
            pygame.draw.rect(screen, color, (x * step_x, top, DOMINO_WIDTH * SCALE, DOMINO_HEIGHT * SCALE))
    pygame.draw.rect(screen, 'dark green', send_button)
    pygame.draw.rect(screen, 'dark red', stop_button)
    screen.blit(font.render('Send', True, 'white'), (30, HEIGHT + 13))
    screen.blit(font.render('Stop', True, 'white'), (325, HEIGHT + 13))
    screen.blit(font.render(f'dominoes: {len(selected)}', True, 'white'), (130, HEIGHT + 13))



def click(pos):
    x = int(pos[0] / step_x)
    y = rows - 1 - int(pos[1] / step_y)
    if x >= cols or y < 0:
        return
    if (x, y) in selected:
        selected.remove((x, y))
    else:
        selected.append((x, y))


def send_next():
    global waiting
    if len(to_send) > 0:
        x, y = to_send.pop(0)
        arduinoData.write(f'{x},{y}\n'.encode())
        print('sent', x, y)
        waiting = True
    else:
        print('finished')
        waiting = False

def stop():
    arduinoData.write('STOP')
    print('stopped')

# main loop
run = True
while run:
    timer.tick(fps)
    screen.fill('black')
    draw_screen()
    if arduinoData and arduinoData.inWaiting() > 0:
        answer = arduinoData.readline().decode().strip()
        if answer == 'done' and waiting:
            send_next()
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            run = False
        if event.type == pygame.MOUSEBUTTONDOWN:
            if send_button.collidepoint(event.pos):
                if not arduinoData:
                    print('no arduino, the list is:', sorted(selected))
                elif not waiting:
                    to_send = sorted(selected)
                    send_next()
            if stop_button.collidepoint(event.pos):
                if not arduinoData:
                    print('no arduino, stop asked')
                else:
                    stop()
            else:
                click(event.pos)
    pygame.display.flip()
pygame.quit()
