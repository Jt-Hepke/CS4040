import csv                                  # lets us read the csv file
import matplotlib                           # the plotting library
matplotlib.use("Agg")                       # draw to files (no window needed)
import matplotlib.pyplot as plt             # short name for the drawing tools

# Read results.csv into a list of rows
rows = []                                   # an empty list to hold the rows
with open("results.csv") as f:              # open the file
    reader = csv.DictReader(f)              # read it, using the top row as column names
    for row in reader:                      # go through each line
        rows.append(row)                    # add it to our list

# Make one plot for each k
for k in [5, 10, 20, 50]:                   # the four k values
    ns = []                                 # the n values (x-axis)
    dij = []                                # Dijkstra times (y-axis)
    ast = []                                # A* times (y-axis)
    for row in rows:                        # look at every row
        if int(row["k"]) == k:              # only keep rows for this k
            if float(row["dijkstra_ms"]) >= 0:   # skip unreachable runs (-1)
                ns.append(int(row["n"]))                  # save n
                dij.append(float(row["dijkstra_ms"]))     # save Dijkstra's time
                ast.append(float(row["astar_ms"]))        # save A*'s time

    plt.figure()                                          # start a new blank plot
    plt.plot(ns, dij, marker="o", label="Dijkstra")       # draw the Dijkstra line
    plt.plot(ns, ast, marker="s", label="A*")             # draw the A* line
    plt.xlabel("Number of points (n)")                    # label the x-axis
    plt.ylabel("Runtime (ms)")                            # label the y-axis
    plt.title("Dijkstra vs A* (k = " + str(k) + ")")      # give the plot a title
    plt.legend()                                          # show which line is which
    plt.grid(True)                                        # draw light grid lines
    plt.savefig("plot_k" + str(k) + ".png", dpi=150)      # save the picture
    plt.close()                                           # close it before the next one
    print("saved plot_k" + str(k) + ".png")               # tell the screen