#include "main.h"
#include <stdio.h>

/**
 * @brief Test I2C communication with display
 * This function can be called from main to test basic I2C functionality
 */
void Test_I2C_Communication(void)
{
    uint8_t test_addresses[] = {0x3C, 0x3D, 0x27};
    uint8_t found_devices = 0;
    
    printf("Starting I2C communication test...\n");
    
    // Test each possible display address
    for (int i = 0; i < sizeof(test_addresses); i++) {
        printf("Testing address 0x%02X... ", test_addresses[i]);
        
        if (HAL_I2C_IsDeviceReady(&hi2c2, test_addresses[i] << 1, 3, 1000) == HAL_OK) {
            printf("OK - Device found!\n");
            found_devices++;
            
            // Try to send a simple command
            uint8_t test_cmd[] = {0x00, 0xAE}; // Display off command
            if (HAL_I2C_Master_Transmit(&hi2c2, test_addresses[i] << 1, test_cmd, 2, 1000) == HAL_OK) {
                printf("  Command transmission: OK\n");
            } else {
                printf("  Command transmission: FAILED\n");
            }
            
        } else {
            printf("No device\n");
        }
    }
    
    printf("\nI2C test completed. Found %d device(s).\n", found_devices);
    
    if (found_devices == 0) {
        printf("WARNING: No I2C devices found!\n");
        printf("Please check:\n");
        printf("1. Hardware connections (SCL, SDA, VCC, GND)\n");
        printf("2. I2C address configuration\n");
        printf("3. Power supply (3.3V)\n");
        printf("4. Pull-up resistors on SCL and SDA lines\n");
    }
}

/**
 * @brief Test I2C scan functionality
 * Scans all possible I2C addresses and reports found devices
 */
void Test_I2C_Scan(void)
{
    printf("\nStarting I2C address scan...\n");
    printf("Address: 00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F\n");
    
    uint8_t found_devices = 0;
    
    for (uint8_t base = 0; base < 128; base += 16) {
        printf("%02X: ", base);
        
        for (uint8_t offset = 0; offset < 16; offset++) {
            uint8_t address = base + offset;
            
            if (address == 0 || address > 127) {
                printf("   ");
                continue;
            }
            
            if (HAL_I2C_IsDeviceReady(&hi2c2, address << 1, 1, 100) == HAL_OK) {
                printf("%02X ", address);
                found_devices++;
            } else {
                printf("-- ");
            }
        }
        printf("\n");
    }
    
    printf("\nI2C scan completed. Found %d device(s).\n", found_devices);
}

/**
 * @brief Test basic I2C read/write operations
 * @param address: I2C device address to test
 */
void Test_I2C_ReadWrite(uint8_t address)
{
    printf("\nTesting I2C read/write operations with address 0x%02X...\n", address);
    
    // Test write operation
    uint8_t write_data[] = {0x00, 0xAE}; // Display off command
    printf("Testing write operation... ");
    
    if (HAL_I2C_Master_Transmit(&hi2c2, address << 1, write_data, 2, 1000) == HAL_OK) {
        printf("OK\n");
    } else {
        printf("FAILED\n");
        return;
    }
    
    // Test read operation (if device supports it)
    uint8_t read_data[1];
    printf("Testing read operation... ");
    
    if (HAL_I2C_Master_Receive(&hi2c2, address << 1, read_data, 1, 1000) == HAL_OK) {
        printf("OK (received: 0x%02X)\n", read_data[0]);
    } else {
        printf("FAILED (device may not support read)\n");
    }
    
    printf("I2C read/write test completed.\n");
}

/**
 * @brief Test I2C timing and performance
 */
void Test_I2C_Performance(void)
{
    printf("\nTesting I2C performance...\n");
    
    uint8_t test_data[32];
    uint32_t start_time, end_time;
    uint32_t total_time = 0;
    const uint8_t test_iterations = 10;
    
    // Prepare test data
    for (int i = 0; i < 32; i++) {
        test_data[i] = i;
    }
    
    // Test transmission speed
    printf("Testing transmission speed (%d iterations)...\n", test_iterations);
    
    for (int i = 0; i < test_iterations; i++) {
        start_time = HAL_GetTick();
        
        if (HAL_I2C_Master_Transmit(&hi2c2, 0x3C << 1, test_data, 32, 1000) == HAL_OK) {
            end_time = HAL_GetTick();
            uint32_t duration = end_time - start_time;
            total_time += duration;
            printf("  Iteration %d: %lu ms\n", i + 1, duration);
        } else {
            printf("  Iteration %d: FAILED\n", i + 1);
        }
    }
    
    if (total_time > 0) {
        uint32_t avg_time = total_time / test_iterations;
        printf("Average transmission time: %lu ms\n", avg_time);
        printf("Data rate: %.2f bytes/second\n", (float)(32 * 1000) / avg_time);
    }
}

/**
 * @brief Run all I2C tests
 */
void Run_All_I2C_Tests(void)
{
    printf("=== STM32 I2C Communication Test Suite ===\n\n");
    
    // Basic communication test
    Test_I2C_Communication();
    
    // Address scan
    Test_I2C_Scan();
    
    // Performance test
    Test_I2C_Performance();
    
    printf("\n=== All tests completed ===\n");
}
