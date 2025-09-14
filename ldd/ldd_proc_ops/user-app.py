def main():
    print("Hello, User!")

    driver_handler = open('/proc/pyjama_driver', 'r')
    message_from_kernel_space = driver_handler.readline()
    print("Message from kernel space:", message_from_kernel_space)
    driver_handler.close()

    return

main()
