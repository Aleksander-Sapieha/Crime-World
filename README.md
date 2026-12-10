# Crime World

Crime world is a simple game.

The game saves automatically between turns. Saves are stored in
`$HOME/share/.crime-world/save.dat` on Linux and
`%APPDATA%\.crime-world\save.dat` on Windows. The save directory is created
automatically. Old saves written by the previous raw-memory save code are not
compatible; move or remove an invalid save file to start a new game.


## Building from source

```bash
git clone https://github.com/Aleksander-Sapieha/Crime-World
cd Crime-World
make all
```

### If you see incomplete documentation (which is likely), make a pull request.
