def is_prime(n):
    if n <= 1:
        return False
    if n <= 3:
        return True
    if n % 2 == 0 or n % 3 == 0:
        return False
    i = 5
    while i * i <= n:
        if n % i == 0 or n % (i + 2) == 0:
            return False
        i += 6
    return True

def generate_primes(limit):
    primes = []
    for num in range(2, limit):
        if is_prime(num):
            primes.append(num)
    return primes

def write_primes_to_file(primes, filename):
    with open(filename, 'w') as file:
        file.write(', '.join(map(str, primes)) + ', ')

if __name__ == "__main__":
    limit = 100000
    primes = generate_primes(limit)
    write_primes_to_file(primes, 'primes.txt')