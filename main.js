const box1 = document.querySelector(".box1");
const light = document.querySelector(".cursor-light");
if (box1 && light) {
  box1.addEventListener("mousemove", (e) => {
    const r = box1.getBoundingClientRect();
    light.style.setProperty("--x", `${e.clientX - r.left}px`);
    light.style.setProperty("--y", `${e.clientY - r.top}px`);
  });
  box1.addEventListener("mouseenter", () => (light.style.opacity = "1"));
  box1.addEventListener("mouseleave", () => (light.style.opacity = "0"));
}

document.querySelectorAll(".filter-btn").forEach((btn) => {
  btn.addEventListener("click", () => {
    document.querySelectorAll(".filter-btn").forEach((b) => {
      b.classList.toggle("btn-primary", b === btn);
      b.classList.toggle("btn-outline-light", b !== btn);
    });
    const f = btn.dataset.filter;
    document.querySelectorAll(".skill-card").forEach((c) =>
      c.classList.toggle("hidden", f !== "all" && !c.dataset.category.split(" ").includes(f)));
  });
});
