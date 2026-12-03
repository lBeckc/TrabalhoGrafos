pastas : 
include: possui as declaraçoes (.hpp )
src: possui as implementações do programa (.cpp)


Configuração do executável : 

A configuração do ambiente foi feita utilizando o cmake. 
Você deve ter instalado na máquina.
Dê cmake –version para conferir.  

Se estiver instalado, abra o terminal na pasta do projeto que contenha a pasta build,
pertencente ao cmake, e rode : 

cmake -S . -B build
cmake --build build
./build/TrabalhoGrafos

sendo esse último o executável.

