#include "bar02.h"
#include "i2c.h"

#define BAR02_ADDRESS              (0x76 << 1)

#define BAR02_RESET                0x1E
#define BAR02_ADC_READ             0x00
#define BAR02_PROM_BASE            0xA0

#define BAR02_PRESSURE_CMD         0x4A
#define BAR02_TEMPERATURE_CMD      0x5A

#define BAR02_CONVERSION_DELAY_MS  20

static uint16_t calibration[8];

static HAL_StatusTypeDef BAR02_SendCommand(uint8_t command)
{
    return HAL_I2C_Master_Transmit(
        &hi2c3,
        BAR02_ADDRESS,
        &command,
        1,
        HAL_MAX_DELAY
    );
}

static HAL_StatusTypeDef BAR02_ReadADC(uint32_t *value)
{
    uint8_t command = BAR02_ADC_READ;
    uint8_t buffer[3];

    if (HAL_I2C_Master_Transmit(
            &hi2c3,
            BAR02_ADDRESS,
            &command,
            1,
            HAL_MAX_DELAY) != HAL_OK)
    {
        return HAL_ERROR;
    }

    if (HAL_I2C_Master_Receive(
            &hi2c3,
            BAR02_ADDRESS,
            buffer,
            3,
            HAL_MAX_DELAY) != HAL_OK)
    {
        return HAL_ERROR;
    }

    *value = ((uint32_t)buffer[0] << 16)
           | ((uint32_t)buffer[1] << 8)
           | buffer[2];

    return HAL_OK;
}

HAL_StatusTypeDef BAR02_Init(void)
{
    uint8_t address;
    uint8_t buffer[2];

    if (BAR02_SendCommand(BAR02_RESET) != HAL_OK)
    {
        return HAL_ERROR;
    }

    HAL_Delay(5);

    for (uint8_t i = 0; i < 8; i++)
    {
        address = BAR02_PROM_BASE + (i * 2);

        if (HAL_I2C_Master_Transmit(
                &hi2c3,
                BAR02_ADDRESS,
                &address,
                1,
                HAL_MAX_DELAY) != HAL_OK)
        {
            return HAL_ERROR;
        }

        if (HAL_I2C_Master_Receive(
                &hi2c3,
                BAR02_ADDRESS,
                buffer,
                2,
                HAL_MAX_DELAY) != HAL_OK)
        {
            return HAL_ERROR;
        }

        calibration[i] =
            ((uint16_t)buffer[0] << 8) | buffer[1];
    }

    return HAL_OK;
}

HAL_StatusTypeDef BAR02_Read(BAR02_Data *data)
{
    uint32_t raw_pressure;
    uint32_t raw_temperature;

    int64_t dT;
    int64_t temperature;
    int64_t offset;
    int64_t sensitivity;
    int64_t pressure;

    int64_t temperature_correction = 0;
    int64_t offset_correction = 0;
    int64_t sensitivity_correction = 0;

    if (data == NULL)
    {
        return HAL_ERROR;
    }

    if (BAR02_SendCommand(BAR02_PRESSURE_CMD) != HAL_OK)
    {
        return HAL_ERROR;
    }

    HAL_Delay(BAR02_CONVERSION_DELAY_MS);

    if (BAR02_ReadADC(&raw_pressure) != HAL_OK)
    {
        return HAL_ERROR;
    }

    if (BAR02_SendCommand(BAR02_TEMPERATURE_CMD) != HAL_OK)
    {
        return HAL_ERROR;
    }

    HAL_Delay(BAR02_CONVERSION_DELAY_MS);

    if (BAR02_ReadADC(&raw_temperature) != HAL_OK)
    {
        return HAL_ERROR;
    }

    dT = (int64_t)raw_temperature
       - ((int64_t)calibration[5] * 256);

    temperature = 2000
                + ((dT * calibration[6]) / 8388608);

    offset = ((int64_t)calibration[2] * 131072)
           + ((int64_t)calibration[4] * dT / 64);

    sensitivity = ((int64_t)calibration[1] * 65536)
                + ((int64_t)calibration[3] * dT / 128);

    if (temperature < 2000)
    {
        temperature_correction =
            (11 * dT * dT) / 34359738368LL;

        offset_correction =
            (31 * (temperature - 2000)
            * (temperature - 2000)) / 8;

        sensitivity_correction =
            (63 * (temperature - 2000)
            * (temperature - 2000)) / 32;
    }

    temperature -= temperature_correction;
    offset -= offset_correction;
    sensitivity -= sensitivity_correction;

    pressure = ((((int64_t)raw_pressure * sensitivity) / 2097152)
              - offset) / 32768;

    data->pressure_mbar_x100 = (int32_t)pressure;
    data->temperature_c_x100 = (int32_t)temperature;

    data->depth_m =
        (((float)pressure / 100.0f) - 1013.25f) / 97.8f;

    return HAL_OK;
}


/*
 * BAR02.C CHEAT SHEET
 *
 * PURPOSE:
 * Communicates with the Bar02 pressure sensor over I2C3,
 * converts raw sensor data into pressure and temperature,
 * and estimates underwater depth.
 *
 * STARTUP:
 * BAR02_Init();
 *
 * BAR02_Init():
 * 1. Sends the sensor reset command.
 * 2. Reads the factory calibration values from the sensor.
 * 3. Stores calibration values C1 through C6.
 *
 * MEASUREMENT:
 * BAR02_Read(&data);
 *
 * BAR02_Read():
 * 1. Starts a pressure conversion.
 * 2. Waits for the sensor to finish.
 * 3. Reads the raw pressure value D1.
 * 4. Starts a temperature conversion.
 * 5. Waits for the sensor to finish.
 * 6. Reads the raw temperature value D2.
 * 7. Uses calibration values to calculate temperature.
 * 8. Applies low-temperature correction.
 * 9. Uses temperature to correct the pressure calculation.
 * 10. Calculates approximate depth.
 * 11. Stores the final values in the BAR02_Data structure.
 *
 * HELPER FUNCTIONS:
 *
 * BAR02_SendCommand():
 * Sends one command byte to the Bar02 over I2C.
 *
 * BAR02_ReadADC():
 * Reads the Bar02's three-byte raw ADC result and combines
 * the bytes into one 24-bit value.
 *
 * IMPORTANT VARIABLES:
 *
 * calibration[]:
 * Factory calibration coefficients stored inside the sensor.
 *
 * raw_pressure / D1:
 * Unprocessed pressure ADC measurement.
 *
 * raw_temperature / D2:
 * Unprocessed temperature ADC measurement.
 *
 * dT:
 * Difference between the current raw temperature and
 * the factory reference temperature.
 *
 * temperature:
 * Corrected temperature value.
 *
 * offset:
 * Temperature-dependent pressure offset.
 *
 * sensitivity:
 * Temperature-dependent pressure sensitivity.
 *
 * pressure:
 * Final compensated pressure value.
 *
 * UNITS:
 *
 * temperature_c_x100:
 * Temperature stored in hundredths of a degree Celsius.
 * Example: 2150 = 21.50 degrees Celsius.
 *
 * pressure_mbar_x100:
 * Pressure stored in hundredths of a millibar.
 * Example: 101325 = 1013.25 mbar.
 *
 * depth_m:
 * Estimated depth in meters.
 *
 * OVERALL FLOW:
 *
 * I2C command
 *
 * Raw pressure and temperature data
 *
 * Factory calibration
 *
 * Temperature correction
 *
 * Pressure compensation
 *
 * Pressure, temperature, and depth
 */
