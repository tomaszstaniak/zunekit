import path from 'node:path'
import { readCatalogue, type Catalogue } from '../catalogue'

const srcDir = path.resolve(import.meta.dirname, '../../../docs/zune-ui-guide')

declare const data: Catalogue
export { data }

export default {
  watch: [path.join(srcDir, 'catalogue/*.md')],
  load: () => readCatalogue(srcDir),
}
