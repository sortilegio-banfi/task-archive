size(8cm, 6cm);

void vertex(pair pos, string label) {
    filldraw(circle(pos, 0.5), white, black);
    label(label, pos);
}

pair[] positions = {
    (0, 2), (2.5, 2), (2.5, 0), (5, 2), (7.5, 2)
};

string[] labels = {"0", "1", "2", "3", "4"};

draw(positions[0]--positions[1]);
draw(positions[1]--positions[2]);
draw(positions[1]--positions[3]);
draw(positions[3]--positions[4]);

for (int i = 0; i < 5; ++i) {
    vertex(positions[i], labels[i]);
}
