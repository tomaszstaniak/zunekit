import fs from 'node:fs'
import path from 'node:path'
import { defineConfig, type Plugin } from 'vitepress'
import { assetFiles, guidePlugin } from './markdown'
import { catalogueSidebar } from './catalogue'
import { guidelinesSidebar } from './guidelines'

const here = import.meta.dirname
const zunekit = path.resolve(here, '../..')
const srcDir = path.join(zunekit, 'docs/zune-ui-guide')
const outDir = path.join(zunekit, 'build/zune-ui-guide-site')
const base = process.env.GUIDE_BASE || '/'

const CONTENT_TYPES: Record<string, string> = {
  '.png': 'image/png',
  '.c': 'text/plain; charset=utf-8',
  '.h': 'text/plain; charset=utf-8',
  '.txt': 'text/plain; charset=utf-8',
}

// Serves the guide's own files (screenshots, demo source) as they are in
// the preview, and restarts the preview when catalogue or guideline
// metadata changes, since the sidebar is part of the site configuration.
function guideFiles(): Plugin {
  const sidebars = () => JSON.stringify([catalogueSidebar(srcDir), guidelinesSidebar(srcDir)])
  let nav = sidebars()
  return {
    name: 'zune-guide-files',
    configureServer(server) {
      const recheck = (file: string) => {
        const watched = ['catalogue', 'guidelines'].some((d) => file.startsWith(path.join(srcDir, d)))
        if (!watched || !file.endsWith('.md')) return
        let next: string
        try { next = sidebars() } catch (e) { server.config.logger.error(String(e)); return }
        if (next !== nav) {
          nav = next
          const now = new Date()
          fs.utimesSync(path.join(here, 'config.mts'), now, now)
        }
      }
      server.watcher.on('add', recheck).on('unlink', recheck).on('change', recheck)
      server.middlewares.use((req, res, next) => {
        const url = decodeURI((req.url || '').replace(/[?#].*$/, ''))
        const type = CONTENT_TYPES[path.extname(url)]
        if (!type || !url.startsWith(base)) return next()
        const file = path.join(srcDir, url.slice(base.length))
        if (!file.startsWith(srcDir + path.sep) || !fs.existsSync(file)) return next()
        res.setHeader('Content-Type', type)
        fs.createReadStream(file).pipe(res)
      })
    },
  }
}

export default defineConfig({
  title: 'Zune UI Guide',
  description: 'How the parts of Zune, the AROS GUI toolkit, look and behave, and how to use them.',
  lang: 'en',
  base,
  srcDir,
  outDir,
  cleanUrls: false,
  appearance: false,
  lastUpdated: false,
  rewrites: (id) => id.replace(/(^|\/)README\.md$/, '$1index.md'),

  markdown: {
    config: (md) => guidePlugin(md, srcDir, base),
  },

  themeConfig: {
    nav: [
      { text: 'Catalogue', link: '/catalogue/' },
      { text: 'Design basics', link: '/guidelines/' },
      { text: 'Sources', link: '/sources' },
    ],
    sidebar: [
      { text: 'Zune UI Guide', items: [{ text: 'About the guide', link: '/' }] },
      { text: 'Catalogue', items: [{ text: 'All elements', link: '/catalogue/' }, ...catalogueSidebar(srcDir)] },
      { text: 'Design basics', items: [{ text: 'Overview', link: '/guidelines/' }, ...guidelinesSidebar(srcDir)] },
      { text: 'Reference', items: [{ text: 'Sources', link: '/sources' }] },
    ],
    outline: { level: [2, 3], label: 'On this page' },
    search: { provider: 'local' },
    docFooter: { prev: false, next: false },
    footer: { message: 'Zune UI Guide · Work in progress.' },
  },

  vite: {
    plugins: [guideFiles()],
    server: { fs: { allow: [zunekit] } },
    // The pages live outside this directory; resolve their imports here.
    resolve: { alias: [{ find: /^vue($|\/)/, replacement: path.join(here, '../node_modules/vue') + '$1' }] },
  },

  // The build copies referenced files byte for byte next to the pages.
  buildEnd() {
    for (const rel of assetFiles) {
      const dest = path.join(outDir, rel)
      fs.mkdirSync(path.dirname(dest), { recursive: true })
      fs.copyFileSync(path.join(srcDir, rel), dest)
    }
  },
})
