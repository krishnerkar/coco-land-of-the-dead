// Keep localhost, downloaded copies and preview deployments out of the film's audience count.
if (location.hostname === "coco.krish.sh") {
  window.va =
    window.va ||
    function () {
      (window.vaq = window.vaq || []).push(arguments);
    };
  const insights = document.createElement("script");
  insights.defer = true;
  insights.src = "/_vercel/insights/script.js";
  document.head.append(insights);
}
