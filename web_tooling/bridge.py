import asyncio
import websockets
import socket
import json
import logging

logging.basicConfig(level=logging.INFO)

TCP_HOST = '127.0.0.1'
TCP_PORT = 8080
WS_HOST = '127.0.0.1'
WS_PORT = 8765

async def tcp_to_ws_bridge(websocket):
    logging.info("WebSocket Client Connected.")
    
    # Connect to the C++ Engine TCP Socket
    reader, writer = await asyncio.open_connection(TCP_HOST, TCP_PORT)
    logging.info("Connected to C++ TCP Engine.")
    
    try:
        while True:
            # Read telemetry from C++ engine
            data = await reader.readline()
            if not data:
                break
            
            # Broadcast to web dashboard
            await websocket.send(data.decode('utf-8').strip())
            
    except asyncio.CancelledError:
        pass
    except Exception as e:
        logging.error(f"Error: {e}")
    finally:
        logging.info("Disconnecting from C++ Engine.")
        writer.close()
        await writer.wait_closed()

async def main():
    logging.info(f"Starting WebSocket server on ws://{WS_HOST}:{WS_PORT}")
    async with websockets.serve(tcp_to_ws_bridge, WS_HOST, WS_PORT):
        await asyncio.Future()  # run forever

if __name__ == "__main__":
    asyncio.run(main())
