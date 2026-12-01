TASKS = ЗД1 ЗД2 ЗД3 ЗД4 ЗД5 ЗД6 ЗД7

.PHONY: all cpp rust test clean clean-cpp clean-rust zd1 zd2 zd3 zd4 zd5 zd6 zd7

all: cpp rust

cpp:
	@for dir in $(TASKS); do \
		echo "=== [C++] Building $$dir ==="; \
		$(MAKE) -C $$dir; \
	done

rust:
	@for dir in $(TASKS); do \
		echo "=== [Rust] Building $$dir ==="; \
		(cd $$dir/rust && cargo build); \
	done

zd1:
	$(MAKE) -C ЗД1
	(cd ЗД1/rust && cargo build)

zd2:
	$(MAKE) -C ЗД2
	(cd ЗД2/rust && cargo build)

zd3:
	$(MAKE) -C ЗД3
	(cd ЗД3/rust && cargo build)

zd4:
	$(MAKE) -C ЗД4
	(cd ЗД4/rust && cargo build)

zd5:
	$(MAKE) -C ЗД5
	(cd ЗД5/rust && cargo build)

zd6:
	$(MAKE) -C ЗД6
	(cd ЗД6/rust && cargo build)

zd7:
	$(MAKE) -C ЗД7
	(cd ЗД7/rust && cargo build)

test: all
	@./ЗД1/task1 --test
	@./ЗД2/task2 --test
	@./ЗД3/task3 --test
	@./ЗД4/task4 --test
	@./ЗД5/task5 --test
	@./ЗД6/task6 --test
	@./ЗД7/task7 --test
	@for dir in $(TASKS); do \
		echo "=== [Rust] Testing $$dir ==="; \
		(cd $$dir/rust && cargo run --quiet -- --test); \
	done

clean-cpp:
	@for dir in $(TASKS); do \
		$(MAKE) -C $$dir clean; \
	done

clean-rust:
	@for dir in $(TASKS); do \
		(cd $$dir/rust && cargo clean); \
	done

clean: clean-cpp clean-rust
