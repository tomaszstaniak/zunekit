// The catalogue is built from metadata only: the element list in the
// frontmatter of catalogue/README.md, and the frontmatter of each page in
// catalogue/. A new page appears in the catalogue and the sidebar without
// being listed anywhere else.
import fs from 'node:fs'
import path from 'node:path'
import matter from 'gray-matter'

export type Status = 'reviewed' | 'draft' | 'listed'

export interface Entry {
  name: string
  group: string
  classes: string
  status: Status
  summary?: string
  link?: string
}

export interface Group {
  id: string
  title: string
  description?: string
  entries: Entry[]
}

export interface Catalogue {
  groups: Group[]
  hidden?: string
}

const PAGE_STATUSES = ['draft', 'reviewed']

export function readCatalogue(srcDir: string): Catalogue {
  const dir = path.join(srcDir, 'catalogue')
  const index = matter(fs.readFileSync(path.join(dir, 'README.md'), 'utf8')).data
  const groups: Group[] = (index.groups || []).map((g: any) => ({ ...g, entries: [] }))
  const byId = new Map(groups.map((g) => [g.id, g]))
  const fail = (msg: string) => { throw new Error(`catalogue: ${msg}`) }

  const entries = new Map<string, Entry>()
  for (const e of index.elements || []) {
    if (!byId.has(e.group)) fail(`element "${e.name}" has unknown group "${e.group}"`)
    entries.set(e.name.toLowerCase(), { name: e.name, group: e.group, classes: e.classes || '', status: 'listed' })
  }

  for (const file of fs.readdirSync(dir).filter((f) => f.endsWith('.md') && f !== 'README.md').sort()) {
    const fm = matter(fs.readFileSync(path.join(dir, file), 'utf8')).data
    const where = `catalogue/${file}`
    if (!fm.title) fail(`${where} has no title`)
    if (!PAGE_STATUSES.includes(fm.status)) fail(`${where}: status must be one of ${PAGE_STATUSES.join(', ')}`)
    const key = String(fm.element || fm.title).toLowerCase()
    const listed = entries.get(key)
    const group = fm.group || listed?.group
    if (!byId.has(group)) fail(`${where} has unknown group "${group}"`)
    entries.set(key, {
      name: fm.title,
      group,
      classes: fm.classes || listed?.classes || '',
      status: fm.status,
      summary: fm.summary,
      link: '/catalogue/' + file.replace(/\.md$/, ''),
    })
  }

  for (const e of entries.values()) byId.get(e.group)!.entries.push(e)
  return { groups, hidden: index.not_visible }
}

// Sidebar: only pages that exist, under the group they belong to.
export function catalogueSidebar(srcDir: string) {
  return readCatalogue(srcDir).groups
    .map((g) => ({
      text: g.title,
      items: g.entries.filter((e) => e.link).map((e) => ({
        text: e.status === 'draft' ? `${e.name} (draft)` : e.name,
        link: e.link,
      })),
    }))
    .filter((g) => g.items.length)
}
