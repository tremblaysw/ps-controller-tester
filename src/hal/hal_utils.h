#ifndef HAL_UTILS_H
#define HAL_UTILS_H

#define SET_BIT(reg, bit)        ((reg) |= (1u << (bit)))
#define UNSET_BIT(reg, bit)      ((reg) &= ~(1u << (bit)))
#define TOGGLE_BIT(reg, bit)     ((reg) ^= (1u << (bit)))
#define WRITE_BIT(reg, bit, val) ((val) ? SET_BIT((reg), (bit)) : UNSET_BIT((reg), bit))
#define READ_BIT(reg, bit)       ((reg) & (1u << (bit)))

#endif // HAL_UTILS_H
