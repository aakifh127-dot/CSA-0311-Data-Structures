"""Create the input files used by Question 1 (fixed seed, so repeatable)."""
import random, pathlib
d = pathlib.Path(__file__).resolve().parent.parent / "Q1" / "input"
d.mkdir(parents=True, exist_ok=True)
(d / "mess.txt").write_text("""1001 Arun B 1 30
1002 Bhavana L 1 60
1003 Charan D 2 50
1001 Arun L 1 60
1004 Deepa B 2 30
1002 Bhavana D 1 50
1005 Farhan L 2 60
1003 Charan B 1
1004 Deepa D 1 50
1005 Farhan X 1 50
1001 Arun D 1 50
1003 Charan L 1 60
""")
random.seed(42)
names = ["Arun", "Bhavana", "Charan", "Deepa", "Farhan", "Gita", "Hari", "Isha"]
for n in (1000, 10000):
    with open(d / f"mess_{n}.txt", "w") as f:
        for _ in range(n):
            s = random.randrange(200)
            f.write(f"{1001+s} {names[s%8]}_{s} {random.choice('BLD')} "
                    f"{random.randint(1,3)} {random.choice((30,40,50,60))}\n")
(d / "empty.txt").write_text("")
(d / "missing_field.txt").write_text("1001 Arun B 1\n")
(d / "qty_zero.txt").write_text("1001 Arun B 0 30\n")
(d / "negative_rate.txt").write_text("1001 Arun B 1 -30\n")
(d / "long_name.txt").write_text("1001 " + "A"*40 + " B 1 30\n")
