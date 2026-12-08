import csv, random, sys

N = int(sys.argv[1])          # kitne records
out = sys.argv[2]             # output file ka naam
random.seed(42)               # har dafa same data aaye

cities   = ["Islamabad", "Lahore", "Karachi", "Peshawar", "Quetta", "Multan", "Faisalabad"]
packages = ["Basic", "Standard", "Premium", "Unlimited"]
names    = ["Ali", "Sara", "Ahmed", "Fatima", "Hassan", "Ayesha", "Usman", "Zainab", "Bilal", "Hira"]

# unique phone numbers (koi number do dafa nahi aayega)
numbers = random.sample(range(3000000000, 3499999999), N)

with open(out, "w", newline="") as f:
    w = csv.writer(f)
    w.writerow(["phone", "name", "city", "package", "balance"])
    for p in numbers:
        w.writerow([p, random.choice(names), random.choice(cities),
                    random.choice(packages), round(random.uniform(0, 5000), 2)])