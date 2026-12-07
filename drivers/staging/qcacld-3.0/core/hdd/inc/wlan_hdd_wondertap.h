/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Qualcomm qcacld-3.0 (WCN3990 / Adrastea) WonderTap backend for Google Wonder.
 *
 * Bridges drivers/android/wonder/ (wondertap_aux_dev) to a dedicated
 * WMI_VDEV_TYPE_NDI virtual interface ("wondertap0"), using:
 *  - WMI_MGMT_TX_SEND_CMDID (with wmi_tx_send_params) for raw 802.11 TX
 *  - WMI_MGMT_RX_EVENTID for AWDL Action / Management RX with HW TSF
 *  - Helium ol_rx MSDU intercept + 802.11 QoS Data reconstruction for AWDL Data RX
 *  - WMI_VDEV_ADD_MAC_ADDR_TO_RX_FILTER_CMDID for HW 802.11 SIFS ACKs
 *  - WMI_VDEV_TSF_TSTAMP_ACTION_CMDID / WMI_VDEV_TSF_REPORT_EVENTID for HW TSF
 */

#ifndef __WLAN_HDD_WONDERTAP_H__
#define __WLAN_HDD_WONDERTAP_H__

#include <linux/types.h>
#include <linux/netdevice.h>

struct hdd_context;
struct hdd_adapter;
struct sk_buff;

struct wlan_hdd_wondertap_rx_meta {
	uint32_t tsf;
	int8_t rssi_dbm;
	uint16_t seq_num;
	uint8_t tid;
	uint8_t decap_format;
	uint8_t non_qos;
	uint8_t retry;
	uint8_t more_data;
	uint8_t power_mgmt;
	uint8_t fragment;
	uint8_t order;
};

#ifdef WLAN_FEATURE_WONDERTAP

int wlan_hdd_wondertap_register(struct hdd_context *hdd_ctx);
void wlan_hdd_wondertap_unregister(void);
bool wlan_hdd_wondertap_is_active(void);
bool wlan_hdd_wondertap_wants_mon_rx(void);
bool wlan_hdd_wondertap_is_adapter(const struct hdd_adapter *adapter);
void ol_rx_wondertap_reconfig_ring(void);
int hdd_wondertap_switch_fw_mode(struct hdd_context *hdd_ctx,
				 enum QDF_GLOBAL_MODE next_mode,
				 bool rtnl_held);
netdev_tx_t wlan_hdd_wondertap_tx(struct sk_buff *skb,
				  struct net_device *net_dev);
void wlan_hdd_wondertap_rx_mgmt(const uint8_t *frame, uint32_t frame_len,
				uint32_t chan_freq, int32_t rssi,
				uint32_t snr, uint32_t tsf_l32);
bool wlan_hdd_wondertap_rx_data_msdu(uint8_t vdev_id,
				     const uint8_t *data, uint32_t len,
				     const struct wlan_hdd_wondertap_rx_meta *meta);
void wlan_hdd_wondertap_rx_mon_skb(struct sk_buff *skb);
void wlan_hdd_wondertap_rx_filter_status_cb(uint32_t vdev_id, uint32_t status);
void wlan_hdd_wondertap_tsf_report_cb(uint32_t vdev_id,
				      uint32_t tsf_low, uint32_t tsf_high,
				      uint32_t global_tsf_low,
				      uint32_t global_tsf_high);

#else /* !WLAN_FEATURE_WONDERTAP */

static inline int wlan_hdd_wondertap_register(struct hdd_context *hdd_ctx)
{
	return 0;
}

static inline void wlan_hdd_wondertap_unregister(void)
{
}

static inline bool wlan_hdd_wondertap_is_active(void)
{
	return false;
}

static inline bool wlan_hdd_wondertap_wants_mon_rx(void)
{
	return false;
}

static inline void ol_rx_wondertap_reconfig_ring(void)
{
}

static inline bool
wlan_hdd_wondertap_is_adapter(const struct hdd_adapter *adapter)
{
	return false;
}

static inline netdev_tx_t wlan_hdd_wondertap_tx(struct sk_buff *skb,
						struct net_device *net_dev)
{
	dev_kfree_skb_any(skb);
	return NETDEV_TX_OK;
}

static inline void wlan_hdd_wondertap_rx_mgmt(const uint8_t *frame,
					      uint32_t frame_len,
					      uint32_t chan_freq,
					      int32_t rssi, uint32_t snr,
					      uint32_t tsf_l32)
{
}

static inline bool
wlan_hdd_wondertap_rx_data_msdu(uint8_t vdev_id,
				const uint8_t *data, uint32_t len,
				const struct wlan_hdd_wondertap_rx_meta *meta)
{
	return false;
}

static inline void wlan_hdd_wondertap_rx_mon_skb(struct sk_buff *skb)
{
}

static inline void wlan_hdd_wondertap_rx_filter_status_cb(uint32_t vdev_id,
							  uint32_t status)
{
}

static inline void wlan_hdd_wondertap_tsf_report_cb(uint32_t vdev_id,
						    uint32_t tsf_low,
						    uint32_t tsf_high,
						    uint32_t global_tsf_low,
						    uint32_t global_tsf_high)
{
}

#endif /* WLAN_FEATURE_WONDERTAP */

#endif /* __WLAN_HDD_WONDERTAP_H__ */
