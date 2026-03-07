#include "cria_func.h"
#include <stdio.h>
#include <stdlib.h>

/* Caio Nabuco Vogel 2310878 3WA */
/* Vinícius Nahuel Naveiras Coutinho 2311693 3WA */

/* 
Durante a função foram feitas condições igual a essa "if((end & 0xFFFFFFFF00000000) == 0x0)"
isso se deve pela forma que os codigos de maquina funciona, onde se um endereço for maior
que 4 bytes ele terá uma forma de ser escrito, mas se ele ocupar menos ele terá outra.
*/
void cria_func (void* f, DescParam params[], int n, unsigned char codigo[])
{
  int i = 0, j = 0,j1 = 0, j2 = 0, j3 = 0;
  int dif = 0, parans = 0;
  long int end, v, u;
  char inicio[] = {0x55,0x48,0x89,0xe5};
  char fix[36];
  char fix2[3];
  char fim[] = {0xff,0xd0,0xc9,0xc3};
  
  /* Verifica a quantidade de parametros */
  if(n > 3 || n < 0)
  {
    printf("Numero de parametros inválidos\n");
    exit(1);
  }

  /* limpa o array */  
  while(j < 500)
  {
    codigo[j++] = 0x00;
  }	

  j = 0;

  /* 
     push %rbp
     movq %rsp, %rbp 
  */
  while(j < 4)
  {
    codigo[j] = inicio[j];
    j++;
  }

  end = (long int)f;  

  /* move o endereço da f(função) para o %rax */
  if((end & 0xFFFFFFFF00000000) == 0x0)
  {
    codigo[j++] = 0x48;
    codigo[j++] = 0xc7;
    codigo[j++] = 0xc0;
    
    j1 = 0;

    while (j1 < 4)
    {
	v = end & 0xFF;
	end = end >> 8;
    
	codigo[j++] = v;
   
	j1++;
    }
  }
  else
  {
    codigo[j++] = 0x48;
    codigo[j++] = 0xB8;

    end = (long int)f;

    j1 = 0;

    while (j1 < 8)
    {
	v = end & 0xFF;
	end = end >> 8;
    
	codigo[j++] = v;
   
	j1++;
    }
  }

  /* 
  Adiciona todas as movimentações para cada parâmetro de acordo com o pedido
  Se for FIX, manda o valor ou o endereço para a variavel correspondente
  EX:
  movl $50, %edi
  Se for PARAM, repassa o parametro
  EX:
  movl %edi, %esi
  Se for IND, repassa o conteúdo da variável ou ponteiro dados
  EX:
  movq $0x1122334455667788, %rcx
  movl (%rcx), %edi
  */
  while (i < n)
  {
    if(params[i].orig_val == FIX)
    {
      if(params[i].tipo_val == INT_PAR)
      {
        u = params[i].valor.v_int;
        fix[j2++] = (0xBF - dif);
	j1 = 0;
	while(j1 < 4)
	{
	  fix[j2++] = (u & 0xFF);
          u = u >> 8;
	  j1++;
	}
      }
      else if (params[i].tipo_val == PTR_PAR)
      {
	u = (long int)params[i].valor.v_ptr;
	if((u & 0xFFFFFFFF00000000) == 0x0)
  	{
    	  fix[j2++] = 0x48;
    	  fix[j2++] = 0xC7;
    	  fix[j2++] = (0xC7 - dif);
    
    	  j1 = 0;

    	  while (j1 < 4)
    	  {
	    fix[j2++] = (u & 0xFF);
            u = u >> 8;
	    j1++;
    	  }
   	}
  	else
  	{
          fix[j2++] = 0x48;
          fix[j2++] = (0xBF - dif);

	  j1 = 0; 	  
 
          while (j1 < 8)
    	  {
	    fix[j2++] = (u & 0xFF);
            u = u >> 8;
	    j1++;
    	  }  
 	}
      }
    }
    else if (params[i].orig_val == PARAM)
    {
      if(params[i].tipo_val == INT_PAR)
      {
	if(parans == 0)
	{ 
          fix2[j3++] = 0x89;
	  fix2[j3++] = (0xFF-dif);
	  parans++;
	}
	else if(parans == 1)
	{
	  codigo[j++] = 0x89;
	  codigo[j++] = (0xF7-dif);
	  parans++;
	}
	else
	{
	  codigo[j++] = 0x89;
	  codigo[j++] = (0xD7-dif);
	}
      }
      else if(params[i].tipo_val == PTR_PAR)
      {
	if(parans == 0)
	{ 
          fix2[j3++] = 0x48;
	  fix2[j3++] = 0x89;
	  fix2[j3++] = (0xFF-dif);
	  parans++;
	}
	else if(parans == 1)
	{
	  codigo[j++] = 0x48;
	  codigo[j++] = 0x89;
	  codigo[j++] = (0xF7-dif);
	  parans++;
	}
	else
	{
	  codigo[j++] = 0x48;
	  codigo[j++] = 0x89;
	  codigo[j++] = (0xD7-dif);
	}
      }
    }
    else if (params[i].orig_val == IND)
    {
      if(params[i].tipo_val == INT_PAR)
      {
	u = (long int)params[i].valor.v_ptr;
	if((u & 0xFFFFFFFF00000000) == 0x0)
  	{
    	  fix[j2++] = 0x48;
    	  fix[j2++] = 0xC7;
    	  fix[j2++] = 0xC1;
    
    	  j1 = 0;

    	  while (j1 < 4)
    	  {
	    fix[j2++] = (u & 0xFF);
            u = u >> 8;
	    j1++;
    	  }
	  fix[j2++] = 0x8B;
	  fix[j2++] = (0x39 - (dif * 8));
   	}
  	else
  	{
          fix[j2++] = 0x48;
          fix[j2++] = 0xB9;

	  j1 = 0; 	  
 
          while (j1 < 8)
    	  {
	    fix[j2++] = (u & 0xFF);
            u = u >> 8;
	    j1++;
    	  }
	  fix[j2++] = 0x8B;
	  fix[j2++] = (0x39 - (dif * 8));
        }
      }
      else if (params[i].tipo_val == PTR_PAR)
      {
        u = (long int)params[i].valor.v_ptr;
	if((u & 0xFFFFFFFF00000000) == 0x0)
  	{
    	  fix[j2++] = 0x48;
    	  fix[j2++] = 0xC7;
    	  fix[j2++] = (0xC7 - dif);
    
    	  j1 = 0;

    	  while (j1 < 4)
    	  {
	    fix[j2++] = (u & 0xFF);
            u = u >> 8;
	    j1++;
    	  }
   	}
  	else
  	{
          fix[j2++] = 0x48;
          fix[j2++] = (0xBF - dif);

	  j1 = 0; 	  
 
          while (j1 < 8)
    	  {
	    fix[j2++] = (u & 0xFF);
            u = u >> 8;
	    j1++;
    	  }  
 	}
      }
    }
    i++;
    /* 
    A seguinte variavel foi criada para ajustar a destinação da movimentacao
    EX:
    movq %rdi, %rdi -> 48 89 FF
    movq %rdi, %rsi -> 48 89 FE
    movq %rdi, %rdx -> 48 89 FA
    Quando vemos a diferencas ao endereços, independente de qual movimento
    sempre a diferenca entre os 3 primeiros parametros será de -1 do FF para o FE
    e -4 de FE para o FA, assim fazendo a variavel dif = dif + i².
    Assim  nao necessitando de varias comparacoes, onde quando
    i = 0 -> dif = 0 -> FF  
    i = 1 -> dif = 1 -> FF - 1 = FE esta certo
    i = 2 -> dif = 5 -> FF - 5 = FA esta certo
    */
    dif = dif + (i*i);
  }
  
  /* 
  tanto o array fix e fix2 servem para mudar a ordem no qual os comandos seriam realizados
  isso se deve por um possível erro que pode ocorrer, onde um valor seria substituido

  EX: mult(int x, int y), onde foi fixado x com o valor 5 e o y continua um parâmetro 
  
  movl $5, %edi
  movl %edi, %esi

  Nesse exemplo, vemos que o valor original enviado foi substituido, dessa forma os arrays
  servem para mudar a ordem e corrigir o erro
  */
  for(i = 0; i < j3;i++)
  {
   codigo[j++] = fix2[i];
  }

  for(i = 0; i < j2;i++)
  {
   codigo[j++] = fix[i];
  }

  i = 0;

  /*  
  call *%rax
  leave
  ret
  */
  while(i < 4)
  {
    codigo[j++] = fim[i++];
  }
  return;
}
