// Design basics are built from metadata, as the catalogue is: the topic list
// in the frontmatter of guidelines/README.md, and the frontmatter of each
// page in guidelines/. A topic links once a page with its title exists.
import fs from 'node:fs'
import path from 'node:path'
import matter from 'gray-matter'

export interface Topic {
  name: string
  about: string
  status: 'draft' | 'reviewed' | 'planned'
  link?: string
}

const PAGE_STATUSES = ['draft', 'reviewed']

export function readGuidelines(srcDir: string): Topic[] {
  const dir = path.join(srcDir, 'guidelines')
  const fail = (msg: string) => { throw new Error(`guidelines: ${msg}`) }
  const index = matter(fs.readFileSync(path.join(dir, 'README.md'), 'utf8')).data
  const topics: Topic[] = (index.topics || []).map((t: any) => ({ name: t.name, about: t.about || '', status: 'planned' }))
  const byName = new Map(topics.map((t) => [t.name.toLowerCase(), t]))
  for (const file of fs.readdirSync(dir).filter((f) => f.endsWith('.md') && f !== 'README.md').sort()) {
    const fm = matter(fs.readFileSync(path.join(dir, file), 'utf8')).data
    const where = `guidelines/${file}`
    if (!fm.title) fail(`${where} has no title`)
    if (!PAGE_STATUSES.includes(fm.status)) fail(`${where}: status must be one of ${PAGE_STATUSES.join(', ')}`)
    const link = '/guidelines/' + file.replace(/\.md$/, '')
    const t = byName.get(String(fm.title).toLowerCase())
    if (t) Object.assign(t, { status: fm.status, link, about: fm.summary || t.about })
    else topics.push({ name: fm.title, about: fm.summary || '', status: fm.status, link })
  }
  return topics
}

// Sidebar: the overview and the pages that exist, in topic order.
export function guidelinesSidebar(srcDir: string) {
  return readGuidelines(srcDir)
    .filter((t) => t.link)
    .map((t) => ({ text: t.status === 'draft' ? `${t.name} (draft)` : t.name, link: t.link }))
}
