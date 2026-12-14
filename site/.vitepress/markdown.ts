// Markdown rules for the guide. The Markdown files stay plain, readable
// Markdown; everything site-specific is derived here at build time.
import fs from 'node:fs'
import path from 'node:path'
import type MarkdownIt from 'markdown-it'

// Files referenced from Markdown that are not pages (screenshots, demo
// sources). They are served from the source tree as they are and copied to
// the output by the build, so a reader gets the original bytes, never a
// re-encoded or resized copy.
export const assetFiles = new Set<string>()

const MARKS: Record<string, [string, string]> = {
  runtime: ['runtime', 'checked at runtime'],
  source: ['source', 'checked in source'],
  'to check': ['tocheck', 'to check'],
  'checked at runtime': ['runtime', 'checked at runtime'],
  'checked in source': ['source', 'checked in source'],
}

function escapeHtml(s: string) {
  return s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/"/g, '&quot;')
}

function isLocal(url: string) {
  return !/^[a-z][a-z0-9+.-]*:/i.test(url) && !url.startsWith('//') && !url.startsWith('#')
}

// A page-relative reference to a file inside the guide, as a site path.
function resolveAsset(srcDir: string, env: any, url: string): string {
  const clean = decodeURI(url.replace(/[?#].*$/, ''))
  const abs = path.resolve(path.dirname(env.path), clean)
  const rel = path.relative(srcDir, abs)
  if (rel.startsWith('..') || path.isAbsolute(rel)) {
    throw new Error(`${path.relative(srcDir, env.path)}: ${url} is outside the guide`)
  }
  if (!fs.existsSync(abs)) {
    throw new Error(`${path.relative(srcDir, env.path)}: ${url} does not exist`)
  }
  assetFiles.add(rel.split(path.sep).join('/'))
  return '/' + rel.split(path.sep).join('/')
}

function pngSize(file: string): [number, number] | null {
  const b = fs.readFileSync(file)
  if (b.length < 24 || b.toString('latin1', 12, 16) !== 'IHDR') return null
  return [b.readUInt32BE(16), b.readUInt32BE(20)]
}

export function guidePlugin(md: MarkdownIt, srcDir: string, base: string) {
  const withBase = (p: string) => (base + p).replace(/\/+/g, '/')

  // Links: README.md is a directory's index page; links to other files
  // (the demo source) become downloads of the original file.
  const linkOpen = md.renderer.rules.link_open!
  md.renderer.rules.link_open = (tokens, idx, options, env, self) => {
    const token = tokens[idx]
    const href = token.attrGet('href')
    if (href && isLocal(href)) {
      const pathname = href.replace(/[?#].*$/, '')
      if (/(^|\/)README\.md$/.test(pathname)) {
        token.attrSet('href', href.replace(/README\.md/, 'index.md'))
      } else if (pathname && !/\.(md|html)$/.test(pathname) && !pathname.endsWith('/')) {
        token.attrSet('href', withBase(resolveAsset(srcDir, env, href)))
        token.attrSet('download', '')
        token.attrJoin('class', 'z-download')
      }
    }
    return linkOpen(tokens, idx, options, env, self)
  }

  // Screenshots: shown at their own pixel size, with a link to the original
  // file. "name-anim.png" next to "name-a.png" is an animation of real
  // frames; readers who ask for reduced motion get the first frame instead.
  md.renderer.rules.image = (tokens, idx, _options, env) => {
    const token = tokens[idx]
    const src = token.attrGet('src') || ''
    const alt = escapeHtml(token.content)
    if (!isLocal(src)) return `<img src="${escapeHtml(src)}" alt="${alt}">`
    const sitePath = resolveAsset(srcDir, env, src)
    const file = path.join(srcDir, sitePath)
    const size = pngSize(file)
    const dims = size ? ` width="${size[0]}" height="${size[1]}"` : ''
    // Bound, not literal, attributes: Vue would otherwise turn the path into
    // a bundled (and for small files inlined) copy of the image.
    const bind = (p: string) => `"'${withBase(p)}'"`
    let img = `<img :src=${bind(sitePath)} alt="${alt}"${dims}>`
    let what = size ? `${size[0]} × ${size[1]} px` : ''
    const frames: string[] = []
    const still = sitePath.replace(/-anim\.png$/, '-a.png')
    if (still !== sitePath && fs.existsSync(path.join(srcDir, still))) {
      assetFiles.add(still.slice(1))
      img = `<picture><source media="(prefers-reduced-motion: reduce)" :srcset=${bind(still)}>${img}</picture>`
      what = `animated PNG, ${what}`
      // Each frame is also there as its own file.
      for (const [n, letter] of ['a', 'b', 'c', 'd', 'e', 'f'].entries()) {
        const frame = sitePath.replace(/-anim\.png$/, `-${letter}.png`)
        if (!fs.existsSync(path.join(srcDir, frame))) break
        assetFiles.add(frame.slice(1))
        frames.push(`<a class="z-shot-original" href="${withBase(frame)}">frame ${n + 1}</a>`)
      }
    }
    return `<span class="z-shot"><span class="z-shot-frame">${img}</span>` +
      `<a class="z-shot-original" href="${withBase(sitePath)}">` +
      `Open original <span class="z-shot-size">(${what})</span></a>` +
      (frames.length ? `<span class="z-shot-frames">; single frames: ${frames.join(', ')}</span>` : '') + `</span>`
  }

  // Keep verification details at the end of the page, out of the introduction.
  md.core.ruler.push('guide_checked_on', (state) => {
    const fm = state.env?.frontmatter || {}
    if (!fm.checked_on?.length) return
    const t = new state.Token('html_block', '', 0)
    t.content = '<CheckedOn />\n'
    state.tokens.push(t)
  })

  // Evidence marks: *runtime*, *source* and *to check* in the text become
  // labelled badges, so a reader can tell at a glance what was run and what
  // was only read.
  md.core.ruler.push('guide_marks', (state) => {
    const systems: string[] = (state.env?.frontmatter?.checked_on || []).map((s: any) => String(s.id))
    // Only the first mention of each system links to it; later ones would
    // add a stop to the keyboard order for every sentence.
    const linked = new Set<string>()
    for (const block of state.tokens) {
      if (block.type !== 'inline' || !block.children) continue
      const ch = block.children
      for (let i = 0; i + 2 < ch.length; i++) {
        if (ch[i].type === 'em_open' && ch[i + 1].type === 'text' && ch[i + 2].type === 'em_close') {
          const mark = MARKS[ch[i + 1].content.toLowerCase()]
          if (!mark) continue
          const t = new state.Token('html_inline', '', 0)
          t.content = `<span class="z-mark z-mark-${mark[0]}">${mark[1]}</span>`
          ch.splice(i, 3, t)
        }
      }
      if (!systems.length) continue
      // System names link to the description of that system on the page.
      const re = new RegExp(`(?<![\\w-])(${systems.map((s) => s.replace(/[-.]/g, '\\$&')).join('|')})(?![\\w-])`, 'g')
      let inLink = 0
      for (let i = 0; i < ch.length; i++) {
        if (ch[i].type === 'link_open') inLink++
        if (ch[i].type === 'link_close') inLink--
        if (inLink || ch[i].type !== 'text' || !re.test(ch[i].content)) continue
        re.lastIndex = 0
        const parts = ch[i].content.split(re)
        const out = parts.map((p, k) => {
          const link = k % 2 === 1 && !linked.has(p)
          if (link) linked.add(p)
          const t = new state.Token(link ? 'html_inline' : 'text', '', 0)
          t.content = link ? `<a class="z-system" href="#system-${p}">${escapeHtml(p)}</a>` : p
          return t
        })
        ch.splice(i, 1, ...out)
        i += out.length - 1
      }
    }
  })
}
