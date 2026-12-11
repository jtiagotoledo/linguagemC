#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "cpf.h"

bool validarCpf(char cpf[]){
    int soma1DV = 0;
    int soma2DV = 0;
    int pesoDecres10 = 10;
    int pesoDecres11 = 11;
    
    //verificação do tamanho do cpf
    if(strlen(cpf)!=14){
        printf("Digite o cpf no seguinte formato 123.456.789-00\n");
        return false;
    } 

    //verificação da pontuação
    if(cpf[3]!='.' || cpf[7]!='.' || cpf[11]!='-') {
        printf("Digite o cpf no seguinte formato 123.456.789-00\n");
        return false;
    }

    //verificação se não é sequência de números iguais
    if(cpf[0]==cpf[1] && cpf[1]==cpf[2] 
            && cpf[2]==cpf[4] && cpf[4]==cpf[5] && cpf[5]==cpf[6]
            && cpf[6]==cpf[8] && cpf[8]==cpf[9] && cpf[9]==cpf[10]
            && cpf[10]==cpf[12] && cpf[12]==cpf[13]) {
        printf("Sequencias de numero iguais nao sao validas\n");
        return false;
    }

    //verificação do primeiro dígito verificador
    for(int i=0; i<11;i++){
        if(cpf[i]=='.') continue;
        soma1DV += ((cpf[i]-'0')*pesoDecres10);
        pesoDecres10--;
        printf("%c",cpf[i]);
    }
    printf("\n");
    int resto1DV = soma1DV % 11;
    int dv1 = (resto1DV<2)? 0: (11-resto1DV);

    printf("A soma do 1DV e: %d\n", soma1DV);
    printf("O primeiro digito e: %d\n", dv1);
    printf("\n");

    //verificação do segundo dígito verificador
    for(int i=0; i<11;i++){
        if(cpf[i]=='.' || cpf[i]=='-') continue;
        soma2DV += ((cpf[i]-'0')*pesoDecres11);
        pesoDecres11--;
        printf("%c",cpf[i]);
    }
    printf("\n");
    soma2DV += (dv1*2);
    int resto2DV = soma2DV % 11;
    int dv2 = (resto2DV<2)? 0: (11-resto2DV);

    printf("A soma do 2DV e: %d\n", soma2DV);
    printf("O segundo digito e: %d\n", dv2);
    printf("\n");

    if((cpf[12]-'0')==dv1 && (cpf[13]-'0')==dv2){
        return true;
    }else{
        return false;
    }
}

/* int main(){
    char cpf[16] = {0};
    bool cpfValido = false;

    while(cpfValido==false){
        printf("Digite um cpf valido: ");
        scanf("%15s",&cpf);
        cpfValido = validarCpf(cpf);
    }
    
    printf("O cpf digitado e valido");
    return 0;
} */