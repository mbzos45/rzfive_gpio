#ifndef GPIO_CONF_H
#define GPIO_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief GPIOを初期化する
 * 
 * RZ/Five sysfs仕様:
 *  gpio番号 = (port * 8 + pin) + 260
 *  /sys/class/gpio/P<port>_<pin>/ が生成される
 *
 * @param port  ポート番号
 * @param pin   ピン番号
 * @return 0: 成功, -1: 失敗
 */
int gpio_init(int port, int pin);

/**
 * @brief GPIOのvalueを反転する
 *
 * @param port  ポート番号
 * @param pin   ピン番号
 * @return 0: 成功, -1: 失敗
 */
int gpio_toggle(int port, int pin);

#ifdef __cplusplus
}
#endif

#endif /* GPIO_CONF_H */