#!/usr/bin/env python

import asyncio
import websockets
import random

async def hello(websocket, path):
    message_counter = 1

    while True:
        recv = await websocket.recv()
        print(f"Recv: {recv}")

        message = f"# {message_counter} \n"
        for i in range(100):

            x = random.random()*10
            y = random.random()*10
            z = random.random()*10
            message += f"{x:.5f};{y:.5f};{z:.5f};"

        message = message[:-1] + '\0'
        
        await websocket.send(message)
        message_counter += 1

start_server = websockets.serve(hello, "localhost", 8765)
asyncio.get_event_loop().run_until_complete(start_server)
asyncio.get_event_loop().run_forever()
