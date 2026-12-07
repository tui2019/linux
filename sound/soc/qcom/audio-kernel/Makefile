# SPDX-License-Identifier: GPL-2.0-only
# Modular GKI-compatible Kbuild for CAF audio-kernel (audio-kernel-legacy.lnx.6.12.r1-rel)
# + Samsung/TI TAS256x SmartAmp for SM-P613 (atoll / sm7125).
# Works both built-in (CONFIG_QCOM_CAF_AUDIO=y) and modular (*_dlkm.ko, =m).

AUDIO_ROOT := $(srctree)/sound/soc/qcom/audio-kernel

ccflags-y += \
	-I$(AUDIO_ROOT)/include \
	-I$(AUDIO_ROOT)/include/uapi \
	-I$(AUDIO_ROOT)/asoc \
	-I$(AUDIO_ROOT)/asoc/codecs \
	-I$(AUDIO_ROOT)/asoc/codecs/tas256x \
	-I$(srctree)/drivers/pinctrl \
	-I$(srctree)/drivers/base/regmap \
	-include $(AUDIO_ROOT)/config/p613_autoconf.h \
	-D__linux__ \
	-Wno-unused-variable \
	-Wno-unused-function \
	-Wno-missing-prototypes \
	-Wno-format \
	-Wno-enum-conversion \
	-Wno-sometimes-uninitialized \
	-Wno-uninitialized

# 1. IPC & DSP foundation
obj-$(CONFIG_QCOM_CAF_AUDIO) += q6_pdr_dlkm.o
q6_pdr_dlkm-y := dsp/audio_pdr.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += q6_notifier_dlkm.o
q6_notifier_dlkm-y := \
	dsp/audio_notifier.o \
	dsp/audio_ssr.o \
	dsp/msm-audio-event-notify.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += apr_dlkm.o
apr_dlkm-y := \
	ipc/apr.o \
	ipc/apr_v2.o \
	ipc/apr_tal_rpmsg.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += adsp_loader_dlkm.o
adsp_loader_dlkm-y := dsp/adsp-loader.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += q6_dlkm.o
q6_dlkm-y := \
	dsp/audio_calibration.o \
	dsp/audio_cal_utils.o \
	dsp/q6adm.o \
	dsp/q6afe.o \
	dsp/q6asm.o \
	dsp/q6audio-v2.o \
	dsp/q6voice.o \
	dsp/q6core.o \
	dsp/q6common.o \
	dsp/rtac.o \
	dsp/q6lsm.o \
	dsp/adsp_err.o \
	dsp/msm_audio_ion.o \
	dsp/avtimer.o \
	dsp/digital-cdc-rsc-mgr.o \
	dsp/q6_init.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += native_dlkm.o
native_dlkm-y := \
	dsp/codecs/q6audio_v2.o \
	dsp/codecs/q6audio_v2_aio.o \
	dsp/codecs/audio_utils_aio.o \
	dsp/codecs/audio_utils.o \
	dsp/codecs/audio_native.o \
	dsp/codecs/aac_in.o \
	dsp/codecs/amrnb_in.o \
	dsp/codecs/amrwb_in.o \
	dsp/codecs/audio_aac.o \
	dsp/codecs/audio_alac.o \
	dsp/codecs/audio_amrnb.o \
	dsp/codecs/audio_amrwb.o \
	dsp/codecs/audio_amrwbplus.o \
	dsp/codecs/audio_ape.o \
	dsp/codecs/audio_evrc.o \
	dsp/codecs/audio_g711alaw.o \
	dsp/codecs/audio_g711mlaw.o \
	dsp/codecs/audio_hwacc_effects.o \
	dsp/codecs/audio_mp3.o \
	dsp/codecs/audio_multi_aac.o \
	dsp/codecs/audio_qcelp.o \
	dsp/codecs/audio_wma.o \
	dsp/codecs/audio_wmapro.o \
	dsp/codecs/evrc_in.o \
	dsp/codecs/g711alaw_in.o \
	dsp/codecs/g711mlaw_in.o \
	dsp/codecs/qcelp_in.o

# 2. SoC (snd_event, LPI pinctrl, SoundWire bus + master controller)
obj-$(CONFIG_QCOM_CAF_AUDIO) += snd_event_dlkm.o
snd_event_dlkm-y := soc/snd_event.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += pinctrl_lpi_dlkm.o
pinctrl_lpi_dlkm-y := soc/pinctrl-lpi.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += swr_dlkm.o
swr_dlkm-y := \
	soc/regmap-swr.o \
	soc/soundwire.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += swr_ctrl_dlkm.o
swr_ctrl_dlkm-y := soc/swr-mstr-ctrl.o

# 3. ASoC Codecs (WCD core, Bolero, WCD938x, Stub, TI TAS256x SmartAmp)
obj-$(CONFIG_QCOM_CAF_AUDIO) += wcd_core_dlkm.o
wcd_core_dlkm-y := \
	asoc/codecs/wcd9xxx-core-init.o \
	asoc/codecs/msm-cdc-pinctrl.o \
	asoc/codecs/msm-cdc-supply.o \
	asoc/codecs/wcd-irq.o \
	asoc/codecs/wcd-clsh.o \
	asoc/codecs/wcdcal-hwdep.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += wcd9xxx_dlkm.o
wcd9xxx_dlkm-y := \
	asoc/codecs/wcd9xxx-soc-init.o \
	asoc/codecs/audio-ext-clk-up.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += stub_dlkm.o
stub_dlkm-y := asoc/codecs/msm_stub.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += mbhc_dlkm.o
mbhc_dlkm-y := \
	asoc/codecs/wcd-mbhc-v2.o \
	asoc/codecs/wcd-mbhc-adc.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += bolero_cdc_dlkm.o
bolero_cdc_dlkm-y := \
	asoc/codecs/bolero/bolero-cdc.o \
	asoc/codecs/bolero/bolero-cdc-utils.o \
	asoc/codecs/bolero/bolero-cdc-regmap.o \
	asoc/codecs/bolero/bolero-cdc-tables.o \
	asoc/codecs/bolero/bolero-clk-rsc.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += va_macro_dlkm.o
va_macro_dlkm-y := asoc/codecs/bolero/va-macro.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += tx_macro_dlkm.o
tx_macro_dlkm-y := asoc/codecs/bolero/tx-macro.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += rx_macro_dlkm.o
rx_macro_dlkm-y := asoc/codecs/bolero/rx-macro.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += wcd938x_dlkm.o
wcd938x_dlkm-y := \
	asoc/codecs/wcd938x/wcd938x.o \
	asoc/codecs/wcd938x/wcd938x-regmap.o \
	asoc/codecs/wcd938x/wcd938x-tables.o \
	asoc/codecs/wcd938x/wcd938x-mbhc.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += wcd938x_slave_dlkm.o
wcd938x_slave_dlkm-y := asoc/codecs/wcd938x/wcd938x-slave.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += tas256x_dlkm.o
tas256x_dlkm-y := \
	asoc/codecs/tas256x/os_layer/src/tas256x-codec.o \
	asoc/codecs/tas256x/os_layer/src/tas256x-regmap.o \
	asoc/codecs/tas256x/physical_layer/src/tas256x.o \
	asoc/codecs/tas256x/logical_layer/src/tas256x-logic.o \
	asoc/codecs/tas256x/algo/src/tas25xx-algo-common.o \
	asoc/codecs/tas256x/algo/src/tas25xx-calib.o \
	asoc/codecs/tas256x/algo/src/tas25xx-algo-intf.o \
	asoc/codecs/tas256x/algo/platform/qcom/tas25xx-algo-qdsp-intf.o \
	asoc/codecs/tas256x/misc/tas256x-misc.o \
	asoc/codecs/tas256x/algo/src/tas25xx-calib-validation.o

# 4. ASoC Platform & Machine Driver (Kona/Atoll)
obj-$(CONFIG_QCOM_CAF_AUDIO) += platform_dlkm.o
platform_dlkm-y := \
	asoc/msm-audio-effects-q6-v2.o \
	asoc/msm-compress-q6-v2.o \
	asoc/msm-dai-fe.o \
	asoc/msm-dai-q6-hdmi-v2.o \
	asoc/msm-dai-q6-v2.o \
	asoc/msm-dai-stub-v2.o \
	asoc/msm-lsm-client.o \
	asoc/msm-pcm-afe-v2.o \
	asoc/msm-pcm-dtmf-v2.o \
	asoc/msm-pcm-hostless.o \
	asoc/msm-pcm-host-voice-v2.o \
	asoc/msm-pcm-loopback-v2.o \
	asoc/msm-pcm-q6-noirq.o \
	asoc/msm-pcm-q6-v2.o \
	asoc/msm-pcm-routing-v2.o \
	asoc/msm-pcm-routing-devdep.o \
	asoc/msm-pcm-voice-v2.o \
	asoc/msm-pcm-voip-v2.o \
	asoc/msm-qti-pp-config.o \
	asoc/platform_init.o

obj-$(CONFIG_QCOM_CAF_AUDIO) += machine_dlkm.o
machine_dlkm-y := asoc/kona.o
