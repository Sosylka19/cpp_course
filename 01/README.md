# cpp_course
Here is going to be tasks for cpp course

## Запуск

```
git clone https://github.com/Sosylka19/cpp_course && cd cpp_course && cd 01
```

> Должен быть установлен gtest(сборка для мака)
MacOS:
```zsh
brew install googletest
```
Linux: как нибудь скачайте пожалуйста(вот ссылка [скачивание gtest](https://stackoverflow.com/questions/13513905/how-to-set-up-googletest-as-a-shared-library-on-linux))
Windows:
```bash
sudo apt install build-essential libgtest-dev cmake
cd /usr/src/gtest && sudo cmake . && sudo make && sudo cp lib/*.a /usr/lib
```

Then(for all):
```
make && make test
```
