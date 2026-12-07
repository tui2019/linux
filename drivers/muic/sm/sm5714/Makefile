subdir-ccflags-y := -Wformat
obj-$(CONFIG_MUIC_SM5714)	+= muic_sm5714.o
muic_sm5714-y			:= sm5714-muic.o sm5714-muic-afc.o
ifneq ($(filter y m,$(CONFIG_MUIC_SUPPORT_PDIC)),)
muic_sm5714-y			+= sm5714-muic-pdic.o
endif

ccflags-y += -Wno-missing-prototypes
