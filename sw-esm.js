// The demo has no service worker. Browsers that installed one from an earlier
// version fetch this file in its place: it removes itself and its caches, so
// that visitors stop seeing the cached page.
self.addEventListener("install", () => self.skipWaiting());
self.addEventListener("activate", async () => {
  for (const key of await caches.keys()) await caches.delete(key);
  await self.registration.unregister();
  for (const client of await self.clients.matchAll({ type: "window" })) {
    client.navigate(client.url);
  }
});
