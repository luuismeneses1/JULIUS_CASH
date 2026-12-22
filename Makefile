CC = gcc
CFLAGS = -Wall -Wextra -g -std=c11 \
         -Iarquivos -Icontas -Ilancamentos -Irelatorios -Iutilitarios
BUILD_DIR = build

SRCS = main.c \
       menu.c \
       arquivos/leitor.c \
       arquivos/persistencia.c \
       contas/conta.c \
       lancamentos/atributos.c \
       lancamentos/historico.c \
       lancamentos/lancamentos.c \
       lancamentos/menu_lancamentos.c \
       relatorios/extrato.c \
       relatorios/menu_relatorio.c \
       relatorios/relatorio.c \
       utilitarios/auxiliares.c \
       utilitarios/saida.c

OBJS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRCS))
TARGET = JULIUS_CASH

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(OBJS:.o=.d)

clean:
	rm -rf $(BUILD_DIR) $(TARGET) $(TARGET).exe

.PHONY: all clean