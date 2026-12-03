GAMEDIR=game
MODULES=pong.wasm pong.js
VUE_DIR=web-pong-game
VUE_WASM_DIR=$(VUE_DIR)/public/wasm

all: build_wasm copy_files

build_wasm:
	make -C $(GAMEDIR) wasm

copy_files:
	mkdir -p $(VUE_WASM_DIR)
	for file in $(MODULES); do \
		cp $(GAMEDIR)/$$file $(VUE_WASM_DIR)/$$file; \
	done

run_server:
	make -C $(VUE_DIR) run

local:
	make -C $(GAMEDIR)

run_local:
	make -C $(GAMEDIR) run

install:
	make -C $(GAMEDIR) install

uninstall:
	make -C $(GAMEDIR) uninstall

clean:
	make -C $(GAMEDIR) clean
	rm -rf $(VUE_WASM_DIR)/*

.PHONY: all build_wasm copy_files run_server local run_local install uninstall clean
