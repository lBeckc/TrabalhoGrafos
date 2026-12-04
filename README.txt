O seguinte comando de terminal recompila as configurações pontu / para o cmake : 
cmake -S . -B build
cmake --build build
./build/TrabalhoGrafos 


pastas : 
include: possui as declaraçoes (.hpp )
src: possui as implementações do programa (.cpp)


Configuração do executável : 

A configuração do ambiente foi feita utilizando o cmake. 
Você deve ter instalado na máquina.
Dê cmake –version para conferir.  

EXECUTÁVEL : 
Se estiver instalado, abra o terminal na pasta do projeto que contenha a pasta build,
pertencente ao cmake, e rode : 

cmake -S . -B build
cmake --build build
./build/TrabalhoGrafos

sendo esse último o executável.

TESTES : 
O Cmake também ajuda na realização de testes, criando um espaço próprio para o arquivo avaliado 
    1-  Voce cria na classe teste um arquivo .cpp que para testar o que quiser, com main, claro
    e usa o assert da <cassert> para realizar os testes, como um assertEquals.

    2 - Adiciona no CMakeLists.txt o caminho para o arquivo de teste ( lembrar dos espaços ): 
    add_executable(NomeArquivoDeTeste testes/testarGrafo.cpp src/NomeArquivoDeTeste)

    3 - Usa o executável do próprio Cmake para a realização do teste chamando o arquivo de teste,
    recompilando o executável (sem o .cpp no final do nome do arquivo de testes) : 
    cmake -S . -B build
    cmake --build build
    ./build/NomeArquivoDeTeste 

    





