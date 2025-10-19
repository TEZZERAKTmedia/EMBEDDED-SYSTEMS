static int access_mode(uint16_t conn_handle, uint16_t attr_handle,
                       struct ble_gatt_access_ctxt *ctxt, void *arg)
{
    (void)conn_handle; (void)attr_handle; (void)arg;

    switch (ctxt->op) {
         case BLE_GATT_ACCESS_OP_READ_CHR: {
             uint8_t v = (uint8_t)g_mode_rw;
             return os_mbuf_append(ctxt->omm, &v, sizeof(v)) == 0 ? 0 : BLE_ATT_ERR_INSUFFICIENT_RES;

         }
   
         case BLE_GATT_ACCESS_OP_WRITE_CHR: {
             if (ctxt->om->om_len < 1) return BLE_AT_ERR_INVALID_ATTR_VALUE_LEN;
             uint8_t v = ctxt->om->om_data[0];
             if (v > DOCK_MODE_PRECISION) v = DOCK_MODE_PRECISION;
             g_mode_rw = (dock_mode_t)v;
             g_ctx.mode = g_mode_rw;
             ESP_LOGI(TAG, "Mode set -> %s", mode_str(g_ctx.mode));
             return 0;
         }

         default: return BLE_ATT_ERR_UNLIKELY;
    }
}

static int access_mode(uint16 conn_handle, uint16 attr_handle)
