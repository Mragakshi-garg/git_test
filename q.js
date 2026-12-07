function canMakeRecipe(pantry, recipe, substitutions) {
    const graph = new Map();
    for (const [a, b] of substitutions) {
        if (!graph.has(a)) {
            graph.set(a, []);
        }
        graph.get(a).push(b);
    }

    // BFS from pantry ingredients
    const reachable = new Set(pantry);
    const queue = [...pantry];

    let front = 0;

    while (front < queue.length) {
        const current = queue[front++];

        const next = graph.get(current) || [];

        for (const ingredient of next) {
            if (!reachable.has(ingredient)) {
                reachable.add(ingredient);
                queue.push(ingredient);
            }
        }
    }

    // Check recipe ingredients
    for (const ingredient of recipe) {
        if (!reachable.has(ingredient)) {
            return "NO";
        }
    }

    return "YES";
}


// TEST CASE
const pantry = ["butter", "sugar"];
const recipe = ["margarine", "sugar"];
const substitutions = [
    ["butter", "margarine"]
];

console.log(canMakeRecipe(pantry, recipe, substitutions));