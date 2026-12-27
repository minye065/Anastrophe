# Anastrophe

Game where you find the pattern in a jumble of text <br>
Play at : https://minye065.github.io/Anastrophe/ <br>

Made with c (Emscripten) <br>
Deployed as static github page <br>

To build yourself just clone and push the project <br>
*Pushes to master deploy automatically <br>
To build locally <br>
```sh
mkdir -p dist
emcc main.c -O2 --shell-file page.html -o dist/index.html
python3 -m http.server -d dist
```

Then open http://localhost:8000